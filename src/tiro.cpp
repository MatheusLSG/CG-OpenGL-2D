#include "../lib/tiro.h"
#include "../lib/desenho.h"
#include "../lib/config.h" 
#include "../lib/transform.h"
#include <GL/gl.h>

void Tiro::desenha()
{
    glPushMatrix();
        // Posicao
        glTranslatef(tiro_pos_atual.x(), tiro_pos_atual.y(), 0);
        glRotatef(tiro_ang, 0,0,1);
        // Desenho
        desenha_elipse_preenchido(tiro_raio, tiro_raio, PONTOS_POR_ELIPSE, tiro_cor);
        desenha_elipse_contorno(tiro_raio, tiro_raio, PONTOS_POR_ELIPSE, PRETO);
    glPopMatrix();
}

void Tiro::move(GLfloat dist)
{
    
    tiro_pos_atual += tiro_dir*dist;
}


bool Tiro::valido(GLfloat t_dif)
{
    tiro_tempo_atual += t_dif;
    return tiro_tempo_atual < tiro_tempo_limite;  
}

bool Tiro::verifica_colisao_jogador(Jogador& jogador)
{
    bool colidiu = false;

    GLfloat j_raio = jogador.raio();
    vec3 j_pos = jogador.pos();

    GLdouble soma_raios = j_raio + this->tiro_raio;
    vec3 vec_diff = (this->tiro_pos_atual - j_pos);
    
    if ( (GLdouble) soma_raios*soma_raios > (GLdouble) vec_diff.length_squared())
    {
        jogador.dano();
        colidiu = true;
    }
    
    return colidiu;
}

bool Tiro::verifica_colisao_obstaculos(const std::list<Obstaculo>& obstaculos)
{

    GLfloat o_raio;
    vec3 o_pos;

    for (Obstaculo o : obstaculos)
    {
        GLfloat o_raio = o.raio();
        vec3 o_pos = o.pos();

        GLfloat soma_raios = o_raio + this->tiro_raio;
        vec3 vec_diff = (this->tiro_pos_atual - o_pos);
        
        if ( (GLdouble) soma_raios*soma_raios > (GLdouble) vec_diff.length_squared())
           return true;
    }
    
    return false;
}


bool Tiro::verifica_colisao_arena()
{ 
    
    GLfloat arena_raio = ARENA_RAIO_PADRAO;
    vec3 arena_pos = vec3(0,0,1);

    GLfloat diff_raios = arena_raio - this->tiro_raio;
    vec3 vec_diff = (this->tiro_pos_atual - arena_pos);
    
    if ( (GLdouble) diff_raios*diff_raios < (GLdouble) vec_diff.length_squared())
        return true;
    
    return false;
}

bool Tiro::verifica_colisao_tiro(const Tiro& outro_tiro)
{ 
    GLfloat soma_raios = outro_tiro.tiro_raio + this->tiro_raio;
    vec3 vec_diff = (this->tiro_pos_atual - outro_tiro.tiro_pos_atual);
    
    if ( (GLdouble) soma_raios*soma_raios > (GLdouble) vec_diff.length_squared())
    { 
        return true;
    }
    
    return false;
}