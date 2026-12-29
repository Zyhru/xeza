#ifndef GL_CORE_H 
#define GL_CORE_H

#include "buffer.h"
//#include "texture.h"
//
//What is the minimum set of fields an item needs so that one function can issue its draw? vao, and possibly an index buffer size?
//Where does the backpack's model matrix live today, and how will its mesh items point at it?

typedef struct {
    vec3 pos;
    float angle;
    vec3 scale;
} transform_t;

typedef struct {
    unsigned int vao;
    list_t* vertex_buff;
    list_t* index_buff; 
    vec3_t random_color;
} mesh_t;

typedef struct { 
    mesh_t* meshes;
    size_t num_of_meshes;
    mat4 model_matrix;
    transform_t transform;
} model_t;

// renderer_t = [shader_t, model_t, object_t] 


/*
// Forward declare or use the struct tag directly
typedef struct Renderer Renderer;
struct Renderer {
    int frame_count;
    // Function pointer taking a pointer to its own struct type
    void (*draw)(Renderer *self);
};

*/

typedef struct object_t object_t;
struct object_t {
    unsigned int shader_id;
    unsigned int vao;
    GLenum draw_mode;
    unsigned int vertices_count;
    mat4 model_matrix;
    
    void (*draw)(object_t *self);
    void (*create)(object_t *self, void *vbo);
};

/*
typedef struct {
    void (*on_event)(void *data);
} Button;

void handle_int(void *data) {
    int code = *(int *)data; // Cast back to int* and dereference
    printf("Int code: %d\n", code);
}

void handle_float(void *data) {
    float code = *(float *)data; // Cast back to float* and dereference
    printf("Float code: %.2f\n", code);
}
*/

void gl_init_transform(model_t* model);
void gl_apply_transform(model_t* model);

// Draws a straight line from one to another in the world, in one color

void gl_create_model(object_t* self, void *vbo);
void gl_create_line(object_t *self, void *vbo);

void gl_debug_line(vec3_t p1, vec3_t p2, vec3_t color, unsigned int *vao);

//mat4 gl_lt_to_mt(transform_t* t1, transform_t* t2);

#endif
