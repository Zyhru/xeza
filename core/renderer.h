#ifndef RENDERER_H
#define RENDERER_H

#include "shader.h"
#include "buffer.h"
#include "gl_core.h"

// ?
#define SHADER_COUNT 2
#define OBJECT_COUNT 4

typedef struct {
    shader_t shd[SHADER_COUNT];
    object_t objects[OBJECT_COUNT];
    char *obj_file;
    //model_t model;
} renderer_t;

// we are initializing the shader, camera, texture, and model?
void renderer_init(renderer_t* r);

/* draw */
void renderer_draw(renderer_t* r);
void renderer_draw_model(renderer_t* r);
void renderer_draw_line(renderer_t* r);
void renderer_use_shader(renderer_t *r, shader_type_e type);

/* create */
void renderer_create_cube(renderer_t *r);
void renderer_create_obj(renderer_t *r);

/*
    * This file will contain handle each compoenent of the Xeza renderer.
    
    * Such as the: 
    * - Shaders
    * - Textures
    * - Drawing
    * - Updating
    * - Camera 
    */ 

#endif
