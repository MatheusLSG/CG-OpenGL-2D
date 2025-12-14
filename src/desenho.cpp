#include "../lib/desenho.h"
#include <GL/gl.h>
#include <GL/glu.h>


void desenha_retangulo_preenchido(GLfloat largura, GLfloat altura,  cor cor)
{
    glColor3fv(cor.e);

    glBegin(GL_POLYGON);
        glVertex2d(-largura/2, 0);
        glVertex2d(largura/2, 0);
        glVertex2d(largura/2, altura);
        glVertex2d(-largura/2, altura);
    glEnd();
}

void desenha_retangulo_contorno(GLfloat largura, GLfloat altura, cor cor)
{
    glColor3fv(cor.e);

    glBegin(GL_LINE_LOOP);
        glVertex2d(-largura/2, 0);
        glVertex2d(largura/2, 0);
        glVertex2d(largura/2, altura);
        glVertex2d(-largura/2, altura);
    glEnd();
}

void desenha_elipse_preenchido(GLfloat raio_hoizontal, GLfloat raio_vertical, GLint numero_pontos, cor cor)
{
    glColor3fv(cor.e);
    
    glBegin(GL_TRIANGLE_FAN);  
        glVertex2f(0, 0); // Ponto central 
        for (int i = 0; i <= numero_pontos; ++i) {
            GLfloat angulo = 2.0f * M_PI * i / numero_pontos;
            GLfloat x = raio_hoizontal * cos(angulo);
            GLfloat y = raio_vertical * sin(angulo);
            glVertex2f(x, y);
        }
    glEnd();
}

void desenha_elipse_contorno(GLfloat raio_hoizontal, GLfloat raio_vertical, GLint numero_pontos, cor cor)
{
    glColor3fv(cor.e);

    glBegin(GL_LINE_LOOP); 
        for (int i = 0; i <= numero_pontos; ++i) {
            GLfloat angulo = 2.0f * M_PI * i / numero_pontos;
            GLfloat x = raio_hoizontal * cos(angulo);
            GLfloat y = raio_vertical * sin(angulo);
            glVertex2f(x, y);
        }
    glEnd();
}