#if !defined(_DESENHO_H_)
#define _DESENHO_H_

#include "../lib/vec3.h"

void desenha_retangulo_preenchido(GLfloat largura, GLfloat altura,  cor cor);

void desenha_retangulo_contorno(GLfloat largura, GLfloat altura, cor cor);

void desenha_elipse_preenchido(GLfloat raio_hoizontal, GLfloat raio_vertical, GLint numero_pontos, cor cor);

void desenha_elipse_contorno(GLfloat raio_hoizontal, GLfloat raio_vertical, GLint numero_pontos, cor cor);

#endif // _DESENHO_H_
