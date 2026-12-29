#include "renderer.h"
#include "api.h"
#include "buffer.h"
#include "gl_core.h"
#include "shader.h"
#include <cglm/mat4.h>
#include <stdio.h>
#include "obj.h"

unsigned int line_vao[3];

//INFO: initializing the shader, camera, texture, and model
void renderer_init(renderer_t* r) {
    printf("Initialzing renderer.");
    
    // load .obj model
    model_t model;
    if(obj_load(&model, r->obj_file) == 1) {
        fprintf(stderr, "ERROR: Failed to load obj file: %s\n", r->obj_file);
        exit(1);
    }

    gl_init_transform(&model);

    r->shd[0].vertex_name = "shaders/vertex.glsl";
    r->shd[0].fragment_name = "shaders/fragment.glsl";
    r->shd[1].vertex_name = "shaders/obj_vertex.glsl";
    r->shd[1].fragment_name = "shaders/obj_fragment.glsl";

    for(int i = 0; i < SHADER_COUNT; ++i) {
        int shd_res = shader_init(r->shd[i].vertex_name, r->shd[i].fragment_name, &r->shd[i]);
        if (shd_res == -1) {
            fprintf(stderr, "Failed to initalize shader");
            exit(1);
        }
    }
   
    /* World Axis Lines (x,y,z) */
    const float p = 0.5f;
    vertex_t line_vbo[6] = {
        {.pos = {0,0,0}, .color = {1,0,0}}, // x1
        {.pos = {p,0,0}, .color = {1,0,0}}, // x2
        
        {.pos = {0,0,0}, .color = {0,1,0}}, // y1
        {.pos = {0,p,0}, .color = {0,1,0}}, // y2

        {.pos = {0,0,0}, .color = {0,0,1}}, // z1
        {.pos = {0,0,p}, .color = {0,0,1}}, // z2
    };

    // Checking to see if the array was set correctly
    for(int i = 0; i < 6; ++i) {
            printf("(%d) - Position: (%f,%f,%f)", i, line_vbo[i].pos.x,   line_vbo[i].pos.y,   line_vbo[i].pos.z);
            printf("(%d) - Color:    (%f,%f,%f)", i, line_vbo[i].color.x, line_vbo[i].color.y, line_vbo[i].color.z);
    }
    
    object_t o[OBJECT_COUNT] = {
        { .create = gl_create_model, .draw_mode = GL_TRIANGLES},
        { .create = gl_create_line,  .draw_mode = GL_LINES},
        { .create = gl_create_line,  .draw_mode = GL_LINES},
        { .create = gl_create_line,  .draw_mode = GL_LINES},
    };

    memcpy(r->objects, o, sizeof(o));
    memcpy(&r->objects[0].model_matrix, model.model_matrix, sizeof(model.model_matrix));
    r->objects[0].create(&r->objects[0], &model.meshes);
    for(int i = 1; i < OBJECT_COUNT; ++i) {
        r->objects[i].create(&r->objects[i], &line_vbo[i]);
    }
}

void renderer_use_shader(renderer_t *r, shader_type_e type) {
    switch(type)  {
        case REGULAR_SHADER:
            glUseProgram(r->shd[0].program);
            break;
        case OBJ_SHADER:
            glUseProgram(r->shd[1].program);
            break;
        case NONE:
            break;
    }
}

void renderer_draw_line(renderer_t *r) {
    for(int i = 0; i < 3; ++i) {
        glBindVertexArray(line_vao[i]);
        glDrawArrays(GL_LINES, 0, 2);
    }
}

void renderer_draw_model(renderer_t* r) {
    for(int i = 0; i < r->model.num_of_meshes; ++i) {
        glBindVertexArray(r->model.meshes[i].vao);
        glDrawElements(GL_TRIANGLES, r->model.meshes[i].index_buff->size, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
}

#if 0
void renderer_create_cube(renderer_t* r) {
    mesh_t cube;
    cube.vertex_buff = list_create(VERTEX_BUFFER);
    cube.index_buff = list_create(INDEX_BUFFER);
  
    list_append(cube.vertex_buff, &(vertex_t){.pos = {-0.5f,  0.5f,  0.5f}, .color = {0.0f, 1.0f, 0.0f}}); // 0
    list_append(cube.vertex_buff, &(vertex_t){.pos = { 0.5f,  0.5f, -0.5f}, .color = {0.0f, 0.0f, 1.0f}}); // 1
    list_append(cube.vertex_buff, &(vertex_t){.pos = { 0.5f,  0.5f,  0.5f}, .color = {1.0f, 0.0f, 0.0f}}); // 2
    list_append(cube.vertex_buff, &(vertex_t){.pos = {-0.5f, -0.5f, -0.5f}, .color = {0.0f, 1.0f, 0.0f}}); // 3
    list_append(cube.vertex_buff, &(vertex_t){.pos = {-0.5f,  0.5f, -0.5f}, .color = {0.0f, 0.0f, 1.0f}}); // 4 (back-top-left)
    list_append(cube.vertex_buff, &(vertex_t){.pos = { 0.5f, -0.5f, -0.5f}, .color = {1.0f, 0.0f, 0.0f}}); // 5
    list_append(cube.vertex_buff, &(vertex_t){.pos = { 0.5f, -0.5f,  0.5f}, .color = {0.0f, 1.0f, 0.0f}}); // 6
    list_append(cube.vertex_buff, &(vertex_t){.pos = {-0.5f, -0.5f,  0.5f}, .color = {1.0f, 1.0f, 0.0f}}); // 7

    unsigned int index_buffer[] = {
      // Front face  
      0, 2, 6,
      0, 6, 7,

      // Back face   
      4, 1, 5,
      4, 5, 3,

      // Left face   
      3, 4, 0,
      3, 0, 7,

      // Right face  
      1, 5, 6,
      1, 6, 2,

      // Top face
      4, 0, 2,
      4, 2, 1,

      // Bottom face 
      3, 7, 6,
      3, 6, 5
    };

    size_t index_length = sizeof(index_buffer) / sizeof(index_buffer[0]);
    printf("Index Buffer Length: %zu\n", index_length);
    for(size_t i = 0; i < index_length; i++) {
        list_append(cube.index_buff, (unsigned int *)&index_buffer[i]);
    }

    gl_create_object(&cube);
    //r->object = cube;

    //list_print(r->object.vertex_buff);
    //list_print(r->object.index_buff);
}
#endif

void renderer_create_obj(renderer_t* r) {
    for(int i = 0; i < r->model.num_of_meshes; ++i) {
        gl_create_model(r->objects);
    }
}
