#include "gl_core.h"
#include "api.h"
#include "buffer.h"

#define SCALE_FACTOR 0.1f

void gl_create_line(object_t *self, void *ptr) {
    if(self == NULL) {
        fprintf(stderr, "ERROR: NULL pointer. %d\n", __LINE__);
        exit(1);
    }
    
    if(ptr == NULL) {
        fprintf(stderr, "ERROR: NULL pointer. %d\n", __LINE__);
        exit(1);
    }
    
    vertex_t buffer = *(vertex_t *) ptr;
    
    //TODO: Figure out how to pass out vao
    unsigned int vbo;
    glGenBuffers(1, &vbo);
    glGenVertexArrays(1, &vbo);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_t) * 2, &buffer, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void *) offsetof(vertex_t, pos));
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void *) offsetof(vertex_t, color));
    glEnableVertexAttribArray(1);
}


void gl_debug_line(vec3_t p1, vec3_t p2, vec3_t color, unsigned int *vao) {
    vertex_t line[] = {
        {p1, color, 0},
        {p2, color, 0},
    };

    unsigned int vbo;
    glGenBuffers(1, &vbo);
    glGenVertexArrays(1, vao);

    glBindVertexArray(*vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_t) * 2, &line, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void *) offsetof(vertex_t, pos));
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void *) offsetof(vertex_t, color));
    glEnableVertexAttribArray(1);
}

void gl_create_model(object_t* self, void *ptr) {
    mesh_t meshes = *(mesh_t *)ptr;
    
    assert(meshes.vertex_buff == NULL);
    assert(meshes.index_buff == NULL);

    /* Creating GL Object */
    unsigned int vbo;
    unsigned int ebo;
    glGenBuffers(1, &vbo); 
    glGenBuffers(1, &ebo);
    glGenVertexArrays(1, &self->vao);

    /* Creating a new state for the newly created objects*/
    glBindVertexArray(self->vao);

    /* load texture */
    //TODO: Apply textures
    //texture_t texture = {0};
    //texture->image 
   
    //printf("[RELEASE] Renderer submission for mesh: {%s}\n", object->name);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    
    glBufferData(GL_ARRAY_BUFFER, sizeof(obj_vertex_t) * meshes.vertex_buff->size, (obj_vertex_t *)meshes.vertex_buff->addr, GL_STATIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * meshes.index_buff->size, (unsigned int*)meshes.index_buff->addr, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(obj_vertex_t), (void *) offsetof(obj_vertex_t, v));
    glEnableVertexAttribArray(0);
}

void gl_init_transform(model_t* model) {
    vec3 position = {0.0f, -0.1f, -0.8f};
    vec3 scale = {SCALE_FACTOR, SCALE_FACTOR, SCALE_FACTOR};
    
    model->transform.angle = 90.0f;
    memcpy(model->transform.pos, position, sizeof(position));
    memcpy(model->transform.scale, scale, sizeof(scale));
}

void gl_apply_transform(model_t* model) {
    vec3 axis = {0.0f, 0.1f, 0.0f};
    glm_translate(model->model_matrix, model->transform.pos);
    glm_rotate(model->model_matrix, glm_rad(model->transform.angle) * glfwGetTime(),  axis);
    glm_scale(model->model_matrix, model->transform.scale);
}
