#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <vector>
#include <list>

#include "../lib/tinyxml2.h"
using namespace tinyxml2;

#include "../lib/config.h"
#include "../lib/desenho.h"
#include "../lib/transform.h"
#include "../lib/jogador.h"
#include "../lib/obstaculo.h"

// VARIAVEIS GLOBAIS

// dados iniciais

GLfloat j1_r = 0;
GLfloat j1_x = 0;
GLfloat j1_y = 0;

GLfloat j2_r = 0;
GLfloat j2_x = 0;
GLfloat j2_y = 0;

GLfloat arena_r = 0;
GLfloat arena_x = 0;
GLfloat arena_y = 0;

std::list<vec3> dados_obstaculos;

// arena

char *arquivo_arena;

// teclas
int teclas[512];

// mouse
GLfloat mouse_pass = 0;
GLfloat mouse_mov = 0;

int mouse_esquerda = 0;

// dimensao da janela
const GLint janela_altura = JANELA_ALTURA;
const GLint janela_largura = JANELA_LARGURA;

// dimensao do viewport
const GLint viewport_altura = VIEWPORT_ALTURA;
const GLint viewport_largura = VIEWPORT_LARGURA;

// texto
static char str[2000];
void * fonte = TEXTO_FONTE;

// jogadores

std::vector<Jogador> jogadores;

// obstaculos

std::list<Obstaculo> obstaculos;

// flags

bool flag_col_tiros = PERMITE_COLISAO_ENTRE_TIROS;
int flag_ganhador = 0;

// DEFINICAO DE FUNCOES ----------------------------------------------------------------------

void inicializacao();
void renderiza_cena();
void idle();

void reinicia_teclas();
void reinicia_flags();

void pressionar_teclas(unsigned char tecla, int x, int y);
void soltar_teclas(unsigned char tecla, int x, int y);

void mouse_press(int botao, int estado, int x, int y);
void mouse_move(int x, int y);

void coleta_dados_arena();

void idle_jogador_1(GLdouble t_dif);
void idle_jogador_2(GLdouble t_dif);
void idle_tiros(std::list<Tiro*>& tiros_aliado, std::list<Tiro*>& tiros_inimigo, Jogador& inimigo, GLdouble t_dif);

void renderiza_texto_direita(vec3 pos, cor cor_texto, char *texto);
void renderiza_texto_esquerda(vec3 pos, cor cor_texto, char *texto);
void renderiza_texto_centro(vec3 pos, cor cor_texto, char *texto);



// MAIN --------------------------------------------------------------------------------------

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "erro: numero de argumento invalido!\n";
        return 1;
    }

    arquivo_arena = argv[1];
    
    // glut
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
 
    // Cria a janela
    glutInitWindowSize(janela_largura, janela_altura);
    glutInitWindowPosition(150,50);
    glutCreateWindow("Trabalho 2D");
 
    // Alocacao das callbacks
    glutDisplayFunc(renderiza_cena);
    glutKeyboardFunc(pressionar_teclas);
    glutIdleFunc(idle);
    glutKeyboardUpFunc(soltar_teclas);
    glutMouseFunc(mouse_press);
    glutPassiveMotionFunc(mouse_move);
    glutMotionFunc(mouse_move);

    // inicializa cena
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 
    
    glMatrixMode(GL_PROJECTION);    //Matriz para configurar projecao

    glOrtho(-viewport_largura/2, viewport_largura/2,    // x: esquerda e direita
            -viewport_altura/2, viewport_altura/2,     // y: baixo e cima       
            -100, 100);             // z: perto e longe

    glMatrixMode(GL_MODELVIEW);     //Matriz de desenho
    glLoadIdentity();

    // Inicializa jogo
    inicializacao();
    
    
    // Loop principal
    glutMainLoop();
    
    return 0;
}


// DECLARACAO DE FUNCOES ----------------------------------------------------------------------
void inicializacao()
{
    glLoadIdentity();
    
    jogadores.clear();
    obstaculos.clear();

    coleta_dados_arena();

    GLfloat arena_prop = (ARENA_RAIO_PADRAO/arena_r);

    jogadores.push_back(
        Jogador(
            arena_prop*j1_r, 
            vec3(
                arena_prop*(j1_x - arena_x), 
                arena_prop*(j1_y - arena_y), 
                1
            ),
            atan2(j2_y - j1_y, j2_x - j1_x) * (180/M_PI), 
            VERDE,
            VERDE_ESCURO
        )
    );

    jogadores.push_back(
        Jogador(
            (ARENA_RAIO_PADRAO/arena_r)*j2_r, 
            vec3(                                               
                arena_prop*(j2_x - arena_x), 
                arena_prop*(j2_y - arena_y), 
                1
            ),
            atan2(j1_y - j2_y, j1_x - j2_x) * (180/M_PI),
            VERMELHO,
            VERMELHO_ESCURO                                         
        )
    );

    for(auto dado : dados_obstaculos)
    {
        obstaculos.push_back(
            Obstaculo(
                vec3(                                               
                    arena_prop*(dado.e[1] - arena_x), 
                    arena_prop*(dado.e[2] - arena_y), 
                    1
                ),
                (ARENA_RAIO_PADRAO/arena_r)*dado.e[0],
                PRETO
            )
        );
    }

    dados_obstaculos.clear();


    reinicia_teclas();  
    reinicia_flags();
}

void reinicia_flags()
{
    flag_col_tiros = PERMITE_COLISAO_ENTRE_TIROS;
    flag_ganhador = 0;
}

void reinicia_teclas()
{
    for(int i=0;i<256;i++)
        teclas[i] = 0;
}

void pressionar_teclas(unsigned char tecla, int x, int y)
{
    teclas[(int)(tecla)] = 1;
}

void soltar_teclas(unsigned char tecla, int x, int y)
{
    teclas[(int)(tecla)] = 0;
}

void mouse_press(int botao, int estado, int x, int y)
{
    if (botao == GLUT_LEFT_BUTTON && estado == GLUT_DOWN) mouse_esquerda = 1;
    else if (botao == GLUT_LEFT_BUTTON && estado == GLUT_UP) mouse_esquerda = 0; 
}

void mouse_move(int x, int y)
{
    mouse_mov = mouse_pass - x; 
    mouse_pass = x;
}

void renderiza_cena()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
 
    desenha_elipse_preenchido(250, 250, 500, AZUL);
    
    for (auto obs : obstaculos)
    {
        obs.desenha();
    }
    
    jogadores[0].desenha_corpo();
    jogadores[1].desenha_corpo();

    jogadores[0].desenha_tiros();
    jogadores[1].desenha_tiros();

    // -> texto
    
    sprintf(str, "Vidas Jogador 1: %d", jogadores[0].vidas());
    vec3 texto_pos = vec3(-viewport_largura/2, viewport_altura/2 , 1); 
    renderiza_texto_direita(
                    texto_pos,
                    VERDE_CLARO, 
                    str
                );
                
    sprintf(str, "Vidas Jogador 2: %d", jogadores[1].vidas());
    texto_pos = vec3(viewport_largura/2, viewport_altura/2 , 1);
    renderiza_texto_esquerda(
                    texto_pos,
                    VERMELHO_CLARO,
                    str
                );
    
    if (flag_ganhador)
    {
        if(flag_ganhador == 1)
        {
            sprintf(str, "Jogador 1 Venceu!");
            texto_pos = vec3(0, TEXTO_FONTE_ALTURA/2, 1);
            renderiza_texto_centro(
                            texto_pos,
                            BRANCO,
                            str
                        );
        }
        else if(flag_ganhador == 2)
        {
            sprintf(str, "Jogador 2 Venceu!");
            texto_pos = vec3(0, TEXTO_FONTE_ALTURA/2, 1);
            renderiza_texto_centro(
                            texto_pos,
                            BRANCO,
                            str
                        );
        }

        sprintf(str, "Pressione 'r' para reiniciar!");
        texto_pos = vec3(0, -TEXTO_FONTE_ALTURA/2, 1);
        renderiza_texto_centro(
                        texto_pos,
                        BRANCO,
                        str
                    );
    }
    

    glutSwapBuffers();
} 

void idle()
{
     // -> Reset
    if (teclas['r'] || teclas['R'])
    {
        inicializacao();
    }
    
    // -> flags
    static bool inversor = false;
    if (teclas['z'] || teclas['Z'])
    {
        inversor = true;
    }
    else if (!(teclas['z'] || teclas['Z']) && inversor)
    {
        flag_col_tiros = !flag_col_tiros;
        inversor = false;
    }

    if (flag_ganhador) 
    {
        glutPostRedisplay();
        return;
    }

    // -> Jogo

    static GLdouble t_ant = glutGet(GLUT_ELAPSED_TIME);
    GLdouble t_atu, t_dif;
    //Pega o tempo que passou do inicio da aplicacao
    t_atu = glutGet(GLUT_ELAPSED_TIME);
    // Calcula o tempo decorrido desde de a ultima frame.
    t_dif = (t_atu - t_ant)/1000;

    //Atualiza o tempo do ultimo frame ocorrido
    t_ant = t_atu;

    // Jogador 1
    idle_jogador_1(t_dif);

    // Jogador 2
    idle_jogador_2(t_dif);

    // Tiros
    idle_tiros(jogadores[0].retorna_tiros(), jogadores[1].retorna_tiros(), jogadores[1], t_dif);
    idle_tiros(jogadores[1].retorna_tiros(), jogadores[0].retorna_tiros(), jogadores[0], t_dif);

    // Ganhador
    if (!jogadores[1].vidas())
    {
        flag_ganhador = 1;
    }
    else if (!jogadores[0].vidas())
    {
        flag_ganhador = 2;
    }
    
    

    glutPostRedisplay();
}

void coleta_dados_arena() {
    XMLDocument doc;
    
    // Carrega xml da arena
    if (doc.LoadFile(arquivo_arena) == XML_SUCCESS) {
        
        // Pega o elemento princpal (svg)
        XMLElement* svg = doc.FirstChildElement("svg");
        
        if (svg) {
            
            // Itera sobre os circulos do svg
            XMLElement* circulo = svg->FirstChildElement("circle");
            for ( ;circulo; circulo = circulo->NextSiblingElement("circle")) {
                
                //Coleta os atributos principais do circulo
                const char* cx      = circulo->Attribute("cx");
                const char* cy      = circulo->Attribute("cy");
                const char* r       = circulo->Attribute("r");
                const char* fill    = circulo->Attribute("fill");
                
                if (!strcmp(fill, "green"))
                {
                    j1_r = std::stof(r);
                    j1_x = std::stof(cx);
                    j1_y = -std::stof(cy);
                }
                else if (!strcmp(fill, "red"))
                {
                    j2_r = std::stof(r);
                    j2_x = std::stof(cx);
                    j2_y = -std::stof(cy);
                }
                else if (!strcmp(fill, "blue"))
                {
                    arena_r = std::stof(r);
                    arena_x = std::stof(cx);
                    arena_y = -std::stof(cy);
                }
                else if (!strcmp(fill, "black"))
                { 
                    dados_obstaculos.push_back(
                        vec3(
                            std::stof(r), 
                            std::stof(cx), 
                            -std::stof(cy)
                        )
                    );
                }  


                //printf("fill:%s \ncx:%s \ncy:%s \nraio:%s \n\n", fill, cx, cy, r);
            }
        }
        else
        {
            printf("Arquivo nao contem elemento svg.\n");
        }
        
    } else {
        exit(printf("Arquivo \"%s\" nao encontrado.\n", arquivo_arena));
    }
}


void idle_jogador_1(GLdouble t_dif)
{
    // Andar
    bool moveu = false;

    if (teclas['w'] || teclas['W'])
    {
        moveu = true;
        jogadores[0].move(t_dif);
    }

    if (teclas['s'] || teclas['S'])
    {
        moveu = true;
        jogadores[0].move(-t_dif);
    }

    if (!moveu)
    { 
        jogadores[0].para();
    }
    

    bool colidiu = 1;
    while (colidiu)
    {
        colidiu = false;
        
        colidiu = colidiu || jogadores[0].verifica_colisao_inimigo(jogadores[1]);
        colidiu = colidiu || jogadores[0].verifica_colisao_obstaculos(obstaculos);
        colidiu = colidiu || jogadores[0].verifica_colisao_arena();
    }
    

    // Girar Corpo
    if (teclas['a'] || teclas['A'])
    {
        jogadores[0].gira_corpo(t_dif);
    }
    if (teclas['d'] || teclas['D'])
    {
        jogadores[0].gira_corpo(-t_dif);
    }

    // Girar Braco
    if (mouse_mov)
    {
        jogadores[0].gira_braco(mouse_mov*t_dif*JOGADOR_POT_VEL_ANGULAR_MOUSE);
        mouse_mov = 0;
    }
    
    
    // Atira
    static int inversao = 0;
    if (mouse_esquerda)
    {
        inversao = 1;
    }
    else if (!mouse_esquerda && inversao)
    {
        jogadores[0].atira();
        //std::cout << "POW! 1\n";
        inversao = 0;
    }
    

}

void idle_jogador_2(GLdouble t_dif)
{
    // Andar
    bool moveu = false;

    if (teclas['o'] || teclas['O'])
    {
        moveu = true;
        jogadores[1].move(t_dif);
    }
    
    if (teclas['l'] || teclas['L'])
    {
        moveu = true;
        jogadores[1].move(-t_dif);
    }

    if (!moveu)
    {
        jogadores[1].para();
    }

    bool colidiu = 1;
    while (colidiu)
    {
        colidiu = false;
        colidiu = colidiu || jogadores[1].verifica_colisao_inimigo(jogadores[0]);
        colidiu = colidiu || jogadores[1].verifica_colisao_obstaculos(obstaculos);
        colidiu = colidiu || jogadores[1].verifica_colisao_arena();
    }
    
    // Girar Corpo
    if (teclas['k'] || teclas['K'])
    {
        jogadores[1].gira_corpo(t_dif);
    }
    
    if (teclas[231] || teclas[199]) // ç e Ç UNICODE
    {
        jogadores[1].gira_corpo(-t_dif);
    }

    // Girar Braco
    if (teclas['4'])
    {
        jogadores[1].gira_braco(t_dif);
    }
    if (teclas['6'])
    {
        jogadores[1].gira_braco(-t_dif);
    }

    // Atira
    static int inversao = 0;
    if (teclas['5'])
    {
        inversao = 1;
    }
    else if (!(teclas['5']) && inversao)
    {
        jogadores[1].atira();
        //std::cout << "POW! 1\n";
        inversao = 0;
    }
    
}

void idle_tiros(std::list<Tiro*>& tiros_aliado, std::list<Tiro*>& tiros_inimigo, Jogador& inimigo, GLdouble t_dif)
{
    for (auto tiro_aliado = tiros_aliado.begin(); tiro_aliado != tiros_aliado.end(); ++tiro_aliado) {
        if((*tiro_aliado)->valido(t_dif))
        {
            (*tiro_aliado)->move(TIRO_VELOCIDADE*t_dif);
            
            bool colidiu = false;

            colidiu = colidiu || (*(*tiro_aliado)).verifica_colisao_jogador(inimigo);
            colidiu = colidiu || (*(*tiro_aliado)).verifica_colisao_obstaculos(obstaculos);
            colidiu = colidiu || (*(*tiro_aliado)).verifica_colisao_arena();
            
            // colisao com outros tiros
            if (flag_col_tiros)
            {
                for (auto tiro_inimigo = tiros_inimigo.begin(); tiro_inimigo != tiros_inimigo.end(); ++tiro_inimigo)
                {
                    if ((*(*tiro_aliado)).verifica_colisao_tiro(*(*tiro_inimigo)))
                    {
                        colidiu = true;
                        auto aux = (*tiro_inimigo);
                        tiro_inimigo = tiros_inimigo.erase(tiro_inimigo);  
                        delete aux;
                    }
                }
            }

            if (colidiu)
            {
                auto aux = (*tiro_aliado);
                tiro_aliado = tiros_aliado.erase(tiro_aliado);  
                delete aux;
            }
                
        }
        else
        { 
            auto aux = (*tiro_aliado);
            tiro_aliado = tiros_aliado.erase(tiro_aliado);  
            delete aux;
        }
    }
}


void renderiza_texto_direita(vec3 pos, cor cor_texto, char *texto)
{
    glColor3fv(cor_texto.e);    
    
    pos = pos - vec3(0,TEXTO_FONTE_ALTURA,0);

    glRasterPos2fv(pos.e); 

    while( *texto ){
        glutBitmapCharacter(fonte, *texto);
        texto++;
    }

}

void renderiza_texto_esquerda(vec3 pos, cor cor_texto, char *texto)
{
    glColor3fv(cor_texto.e); 

    pos = pos - vec3(std::strlen(texto)*TEXTO_FONTE_LARGURA,TEXTO_FONTE_ALTURA,0);
    
    glRasterPos2fv(pos.e); 

    while( *texto ){
        glutBitmapCharacter(fonte, *texto);
        texto++;
    }

}

void renderiza_texto_centro(vec3 pos, cor cor_texto, char *texto)
{
    glColor3fv(cor_texto.e);    

    pos = pos - vec3(std::strlen(texto)*TEXTO_FONTE_LARGURA/2,TEXTO_FONTE_ALTURA/2,0);
    
    glRasterPos2fv(pos.e); 

    while( *texto ){
        glutBitmapCharacter(fonte, *texto);
        texto++;
    }

}
