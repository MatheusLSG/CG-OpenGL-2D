#if !defined(_JOGADOR_H_)
#define _JOGADOR_H_

#include <GL/gl.h> 
#include <list>

#include "../lib/vec3.h"
#include "../lib/tiro.h"
#include "../lib/transform.h"
#include "../lib/obstaculo.h"

//Jogador 
#define CORPO_PROP_L (GLfloat) 1.75
#define CORPO_PROP_C (GLfloat) 0.4
#define PERNA_PROP_L (GLfloat) 0.6
#define PERNA_PROP_C (GLfloat) 1.6
#define BRACO_PROP_L (GLfloat) 0.5
#define BRACO_PROP_C (GLfloat) 1.6
#define VIDAS_INICIAL 3

// momento confia
class Tiro;


class Jogador
{ 
    GLint   jogador_vida;
    GLint   jogador_flag_andando;
    GLfloat jogador_tempo_andando;

    vec3    jogador_pos;
    GLfloat jogador_ang;
    vec3    jogador_dir;
    
    cor     jogador_corpo_cor;   
    cor     jogador_tiro_cor;  
    
    GLfloat cabeca_raio;
    
    GLfloat corpo_larg;
    GLfloat corpo_comp;
    
    GLfloat perna_larg;
    GLfloat perna_comp;
    cor     perna_cor;    
    
    GLfloat braco_larg;
    GLfloat braco_comp;
    GLfloat braco_ang;
    
    std::list<Tiro*> tiros;

public:
    Jogador(GLfloat ini_cabeca_raio, 
            vec3 ini_jogador_pos, 
            GLfloat ini_jogador_ang, 
            cor ini_jogador_corpo_cor, 
            cor ini_jogador_tiro_cor) :
        jogador_vida            {VIDAS_INICIAL},
        jogador_flag_andando    {0},
        jogador_tempo_andando   {0},
        jogador_pos             {ini_jogador_pos},
        jogador_ang             {ini_jogador_ang},
        jogador_dir             {rotacao2D(ini_jogador_ang, vec3(1,0,0))},
        jogador_corpo_cor       {ini_jogador_corpo_cor},
        jogador_tiro_cor        {ini_jogador_tiro_cor},
        cabeca_raio             {ini_cabeca_raio},
        corpo_larg              {ini_cabeca_raio * CORPO_PROP_L}, 
        corpo_comp              {ini_cabeca_raio * CORPO_PROP_C}, 
        perna_larg              {ini_cabeca_raio * PERNA_PROP_L}, 
        perna_comp              {ini_cabeca_raio * PERNA_PROP_C}, 
        braco_larg              {ini_cabeca_raio * BRACO_PROP_L}, 
        braco_comp              {ini_cabeca_raio * BRACO_PROP_C}, 
        braco_ang               {0},
        tiros                   {std::list<Tiro*>()}
    {};

    GLfloat pos_x() const {return jogador_pos.x();};
    GLfloat pos_y() const {return jogador_pos.y();};
    vec3 pos() const {return jogador_pos;};
    GLfloat raio() const {return cabeca_raio;};
    GLint vidas() const {return jogador_vida;};
    

    std::list<Tiro*> &retorna_tiros() {return tiros;};

    void desenha_corpo();
    void desenha_tiros();
    void move(GLfloat t_dif);
    void para();
    void gira_corpo(GLfloat t_dif);
    void gira_braco(GLfloat t_dif);
    void atira();
    bool verifica_colisao_inimigo(const Jogador& inimigo);
    bool verifica_colisao_obstaculos(const std::list<Obstaculo>& obstaculos);
    bool verifica_colisao_arena();
    
    void dano();

};




#endif // _JOGADOR_H_
