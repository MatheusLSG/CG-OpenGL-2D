#include "../lib/obstaculo.h"
#include "../lib/desenho.h"
#include "../lib/config.h" 

#include <GL/gl.h>


void Obstaculo::desenha()
{
    glPushMatrix();
        // Posicao
        glTranslatef(obstaculo_pos.x(), obstaculo_pos.y(), 0);
        // Desenho
        desenha_elipse_preenchido(obstaculo_raio, obstaculo_raio, PONTOS_POR_ELIPSE, obstaculo_cor);
        desenha_elipse_contorno(obstaculo_raio, obstaculo_raio, PONTOS_POR_ELIPSE, PRETO);
    glPopMatrix();
}