#include "../lib/vec3.h"
#include "../lib/transform.h"
#include <GL/gl.h>


vec3 translacao2D(GLfloat dx, GLfloat dy, vec3 ponto)
{
    return ponto + vec3(dx*ponto.z(), dy*ponto.z(), 0);
}

vec3 rotacao2D(GLfloat ang, vec3 ponto)
{
    GLfloat c = cos(ang*(M_PI / 180));
    GLfloat s = sin(ang*(M_PI / 180));
    return vec3(
        ponto.x()*c - ponto.y()*s,
        ponto.x()*s + ponto.y()*c,
        ponto.z()
    );
}