#ifndef _attrib_h_
#define _attrib_h_

#include <GL/glew.h>

typedef struct {
    GLuint program;
    GLint position;
    GLint normal;
    GLint uv;
    GLint matrix;
    GLint sampler;
    GLint camera;
    GLint timer;
    GLint extra1;
    GLint extra2;
    GLint extra3;
    GLint extra4;
    GLint extra5;
} Attrib;

#endif
