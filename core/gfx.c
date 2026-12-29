#include "gfx.h"
#include "gl_core.h"
#include "shader.h"
#include "state.h" // change how this is being included
#include <cglm/mat4.h>
#include <cglm/util.h>
#include <time.h>

// global state
state_t state;

float delta_time = 0.0f;
float last_frame = 0.0f;

void init(char *obj_file) {
    printf("Initializing Xeza Engine.\n");
    camera_t camera;
    window_t window;
    renderer_t renderer;
    input_t input;

    #if 0
    vec3_t v = {0,1,0}; // y
    vec3_t k = {1,0,0}; // x
    vec3_cross(k, v, &k);
    printf("(k x v) -> {%f, %f, %f}", k.x, k.y, k.z);
    model_t model;
    printf("Parsing: %s\n", obj_file);
    if(obj_load(&model, obj_file) == 1) {
        fprintf(stderr, "Failed to load obj file: %s\n", obj_file);
        return;
    }
    //renderer.model = model;
    //gl_init_transform(&renderer.model);
    #endif 
   
    renderer.obj_file = obj_file;

    window.update = update;
    window.render = render;
    window.destroy = destroy;
    
    window_init(&window);
    renderer_init(&renderer);
    camera_init(&camera);
    
    // passing components to global state
    state.camera = camera;
    state.renderer = renderer;
    state.window = window;
    state.input = input;

    window_loop(&state.window);
}

float val = 0.0f;
void update() {
    srand(time(NULL));
    float current_frame = glfwGetTime();
    delta_time = current_frame - last_frame;
    last_frame = current_frame;

    input_check(&state.input, state.window.win);
    camera_update(&state.input, &state.camera, delta_time);

    glm_mat4_identity(state.renderer.objects[0].model_matrix);
    //gl_apply_transform(&state.renderer.model);
}

// TODO: Implement drawing all objects in one go
void render() {
    mat4 mvp;
    mat4 mvp_1;


    // for each object
    // object->draw()
    //
    // [0] = object -> shader_id, 
    
    /* .obj model Draw */
    renderer_use_shader(&state.renderer, OBJ_SHADER);
    glm_mat4_mul(state.camera.perspective, state.camera.view, mvp);
    
    glm_mat4_mul(mvp, state.renderer.model.model_matrix, mvp);
    shader_mat4_uniform(state.renderer.shd[1].program, "mvp", mvp);
    renderer_draw_model(&state.renderer);

    /* Regular Objects Draw */
    // 
    renderer_use_shader(&state.renderer, REGULAR_SHADER);
    glm_mat4_mul(state.camera.perspective, state.camera.view, mvp_1);
    shader_mat4_uniform(state.renderer.shd[0].program, "mvp", mvp_1);
   
    /* Line Drawing */
    renderer_draw_line(&state.renderer);
}

void destroy() {
    model_t model = state.renderer.model;
    for (int i = 0; i < model.num_of_meshes; ++i) {
        list_destroy(model.meshes[i].vertex_buff);
        list_destroy(model.meshes[i].index_buff);
    }

    glfwDestroyWindow(state.window.win);
    glfwTerminate();
    printf("Free'd all resources\n");
}
