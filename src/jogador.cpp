#include "../lib/jogador.h"
#include "../lib/desenho.h"
#include "../lib/config.h" 
#include "../lib/transform.h"
#include "../lib/obstaculo.h"
#include <GL/gl.h>

#define DISTANCIA_RELATIVA_PERNA (GLfloat) 0.25
#define DISTANCIA_RELATIVA_BRACO (GLfloat) 0.75


void Jogador::desenha_corpo()
{
    if(!jogador_vida) return;
    //boneco
    glPushMatrix();
        //posicao
        glTranslatef(jogador_pos.x(), jogador_pos.y(), 0);
        
        //direcao
        glRotatef(jogador_ang, 0,0,1);

        /*
        como desenhei o personagem olhando pra cima, tenho que corrigir o desenho para
        a convencao de angulo que to usando -> 0 graus em +x 
        */
        glRotatef(-90, 0,0,1); 

        //pernas
        glPushMatrix();
            //direita
            glTranslatef(corpo_larg*DISTANCIA_RELATIVA_PERNA, 0, 0);
            desenha_retangulo_preenchido(perna_larg, perna_comp*(sin(jogador_tempo_andando*(M_PI/180)*JOGADOR_VEL_ANIMACAO)), PRETO);
        glPopMatrix();
        
        glPushMatrix();
            //esquerda
            glRotatef(180, 0,0,1);
            glTranslatef(cabeca_raio*DISTANCIA_RELATIVA_PERNA, 0, 0);
            desenha_retangulo_preenchido(perna_larg, perna_comp*(sin(jogador_tempo_andando*(M_PI/180)*JOGADOR_VEL_ANIMACAO)), PRETO);
        glPopMatrix();

        //braco
            glPushMatrix();
                glTranslatef(corpo_larg*DISTANCIA_RELATIVA_BRACO, 0, 0);
                glRotatef(braco_ang, 0,0,1);
                desenha_retangulo_preenchido(braco_larg, braco_comp, jogador_corpo_cor);
                desenha_retangulo_contorno(braco_larg, braco_comp, PRETO);
            glPopMatrix();
        
        //corpo
            desenha_elipse_preenchido(corpo_larg, corpo_comp, PONTOS_POR_ELIPSE, jogador_corpo_cor);
            desenha_elipse_contorno(corpo_larg, corpo_comp, PONTOS_POR_ELIPSE, PRETO);
        
        //cabeca
            desenha_elipse_preenchido(cabeca_raio, cabeca_raio, PONTOS_POR_ELIPSE, jogador_corpo_cor);
            desenha_elipse_contorno(cabeca_raio, cabeca_raio, PONTOS_POR_ELIPSE, PRETO);
        
    glPopMatrix();
}

void Jogador::desenha_tiros()
{
    for (auto tiro = tiros.begin(); tiro != tiros.end(); ++tiro) {
        (*tiro)->desenha();
    }
}

void Jogador::move(GLfloat t_diff)
{
    jogador_pos += jogador_dir*(t_diff*JOGADOR_VEL_DIRECIONAL);
    jogador_tempo_andando = jogador_tempo_andando + t_diff;
    if (jogador_tempo_andando > 1) jogador_tempo_andando -= 1;
    if (jogador_tempo_andando < -1) jogador_tempo_andando += 1;
}

void Jogador::para()
{
    if (jogador_tempo_andando > 0.25) 
        jogador_tempo_andando = 0.5 - jogador_tempo_andando;
    if (jogador_tempo_andando < -0.25) 
        jogador_tempo_andando = -0.5 - jogador_tempo_andando;

    jogador_tempo_andando /= JOGADOR_PROP_PARADA;
}

void Jogador::gira_corpo(GLfloat t_diff)
{
    jogador_ang += t_diff*JOGADOR_VEL_ANGULAR;
    jogador_dir = rotacao2D(t_diff*JOGADOR_VEL_ANGULAR, jogador_dir);
} 

void Jogador::gira_braco(GLfloat t_diff)
{
    braco_ang += t_diff*JOGADOR_BRACO_VEL_ANGULAR;
    if (braco_ang > 45) braco_ang=45;
    else if (braco_ang < -45) braco_ang = -45;
} 

void Jogador::atira()
{

    // pos base
    vec3 tiro_braco_base = vec3(0,0,1);
    tiro_braco_base = translacao2D(corpo_larg*DISTANCIA_RELATIVA_BRACO, 0, tiro_braco_base);
    tiro_braco_base = rotacao2D(-90, tiro_braco_base);
    tiro_braco_base = rotacao2D(jogador_ang, tiro_braco_base);
    tiro_braco_base = translacao2D(jogador_pos.x(), jogador_pos.y(), tiro_braco_base);

    // pos topo
    vec3 tiro_braco_topo = vec3(0,0,1);
    tiro_braco_topo = translacao2D(0, braco_comp, tiro_braco_topo);
    tiro_braco_topo = rotacao2D(braco_ang, tiro_braco_topo);
    tiro_braco_topo = translacao2D(corpo_larg*DISTANCIA_RELATIVA_BRACO, 0, tiro_braco_topo);
    tiro_braco_topo = rotacao2D(-90, tiro_braco_topo);
    tiro_braco_topo = rotacao2D(jogador_ang, tiro_braco_topo);
    tiro_braco_topo = translacao2D(jogador_pos.x(), jogador_pos.y(), tiro_braco_topo);

    // diff para ang
    GLfloat dy = tiro_braco_topo.y() - tiro_braco_base.y();
    GLfloat dx = tiro_braco_topo.x() - tiro_braco_base.x();

    // adiciona
    tiros.push_back( 
                    new Tiro(
                    tiro_braco_topo, 
                    atan2(dy,dx)*(180/M_PI), 
                    braco_larg/2, 
                    jogador_tiro_cor, 
                    this
                )
            );
}

bool Jogador::verifica_colisao_inimigo(const Jogador& inimigo)
{
    bool colidiu = false;

    GLdouble soma_raios = inimigo.cabeca_raio + this->cabeca_raio;
    vec3 vec_diff = (this->jogador_pos - inimigo.jogador_pos);
    
    if ( (GLdouble) soma_raios*soma_raios > (GLdouble) vec_diff.length_squared())
    {
        this->jogador_pos = inimigo.jogador_pos + (vec_diff/vec_diff.length())*(soma_raios + COLISAO_MARGEM);
        colidiu = true;
    }
    
    return colidiu;
}

bool Jogador::verifica_colisao_obstaculos(const std::list<Obstaculo>& obstaculos)
{
    bool colidiu = false;
    GLfloat o_raio;
    vec3 o_pos;

    for (Obstaculo o : obstaculos)
    {
        GLfloat o_raio = o.raio();
        vec3 o_pos = o.pos();

        GLfloat soma_raios = o_raio + this->cabeca_raio;
        vec3 vec_diff = (this->jogador_pos - o_pos);
        
        if ( (GLdouble) soma_raios*soma_raios > (GLdouble) vec_diff.length_squared())
        {
            this->jogador_pos = o_pos + (vec_diff/vec_diff.length())*((soma_raios + COLISAO_MARGEM));
            colidiu = true;
        }
    }
    
    return colidiu;
}


bool Jogador::verifica_colisao_arena()
{
    bool colidiu = false;
    
    GLfloat arena_raio = ARENA_RAIO_PADRAO;
    vec3 arena_pos = vec3(0,0,1);

    GLfloat diff_raios = arena_raio - this->cabeca_raio;
    vec3 vec_diff = (this->jogador_pos - arena_pos);
    
    if ( (GLdouble) diff_raios*diff_raios < (GLdouble) vec_diff.length_squared())
    {
        this->jogador_pos = arena_pos + (vec_diff/vec_diff.length())*(diff_raios - COLISAO_MARGEM);
        colidiu = true;
    }
    
    return colidiu;
}

void Jogador::dano()
{
    jogador_vida -= 1;
}