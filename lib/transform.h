#if !defined(_TRANSFORM_H_)
#define _TRANSFORM_H_

#include "../lib/vec3.h"
#include <GL/gl.h>

vec3 translacao2D(GLfloat dx, GLfloat dy, vec3 ponto);
vec3 rotacao2D(GLfloat ang, vec3 ponto);

#endif // _TRANSFORM_H_
