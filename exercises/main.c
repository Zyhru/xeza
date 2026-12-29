/*
 * Copies, pointers and lifetimes
 *
 * Every bug in this file is one that has shown up in xeza.
 *
 * How to use:
 *   make        build and run all exercises
 *   make asan   build and run with AddressSanitizer (needed for exercise 6)
 *   make clean  delete the builds/ folder
 *
 * For each exercise:
 *   1. Read the code and PREDICT what will happen. Write it down before running.
 *   2. Run it.
 *   3. Fix the code until the exercise says PASS.
 *      You may change functions, structs and call sites. Don't change the check() lines.
 *
 * Read the compiler warnings too. Some of them point straight at the bug.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    float x, y, z;
} vec3_t;

static int passed = 0;
static int total = 0;

static void check(const char *name, int ok) {
    total++;
    passed += ok;
    printf("  %-44s %s\n", name, ok ? "PASS" : "FAIL");
}


/*
 * Exercise 1: the function that does nothing
 *
 * Same bug as the first version of vec3_normalize in tests/math_test.c.
 * vec3_negate should flip the sign of every component of the caller's vector.
 *
 * Fix it twice:
 *   a) make it take a pointer
 *   b) once that passes, change it to return a vec3_t instead
 * Which call site reads more like math?
 */
static vec3_t vec3_negate(vec3_t *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
    return *v;
}

static void ex1(void) {
    puts("Exercise 1");
    vec3_t a = {1.0f, 2.0f, 3.0f};
    vec3_t temp = vec3_negate(&a);
    check("1: a is now (-1, -2, -3)", a.x == -1.0f && a.y == -2.0f && a.z == -3.0f);
    check("2: temp is now (-1, -2, -3)", temp.x == -1.0f && temp.y == -2.0f && temp.z == -3.0f);
}


/*
 * Exercise 2: the loop that does nothing
 *
 * Same shape as the old loop in gfx.c init() that set each mesh's matrix to
 * identity, and as `Object e = r->objects[i];` in renderer_init today.
 *
 * Give mesh i the vao 100 + i, and set element 0 of its matrix to 1.0f.
 */
typedef struct {
    unsigned int vao;
    float model_matrix[16];
} mesh_t;

static void ex2(void) {
    puts("Exercise 2");
    mesh_t meshes[3] = {0};

    for (int i = 0; i < 3; ++i) {
        meshes[i].vao = 100 + i;
        meshes[i].model_matrix[0] = 1.0f;
    }

    check("2: every mesh got its vao",
          meshes[0].vao == 100 && meshes[1].vao == 101 && meshes[2].vao == 102);
    check("2: every mesh got its matrix",
          meshes[0].model_matrix[0] == 1.0f && meshes[1].model_matrix[0] == 1.0f &&
          meshes[2].model_matrix[0] == 1.0f);
}


/*
 * Exercise 3: what does copying a struct actually copy?
 *
 * Nothing to fix. Only predict.
 * `b = a` copies a struct that holds an array AND a pointer. Then b gets changed.
 * Replace each -1 below with the value you expect the ORIGINAL `a` to show.
 * The values are only printed once you've made both predictions.
 */
#define PREDICT_EX3_MATRIX  0   /* a.matrix[0] after b.matrix[0] = 5 */
#define PREDICT_EX3_COUNTER 7   /* *a.counter after *b.counter = 7  */

typedef struct {
    float matrix[4];   /* an array stored INSIDE the struct */
    int *counter;      /* a pointer to something OUTSIDE the struct */
} thing_t;

static void ex3(void) {
    puts("Exercise 3");
    int count = 0;
    thing_t a = { .matrix = {0, 0, 0, 0}, .counter = &count };

    thing_t b = a;
    b.matrix[0] = 5;
    *b.counter = 7;

    if (PREDICT_EX3_MATRIX == -1 || PREDICT_EX3_COUNTER == -1) {
        puts("  (write both predictions at the top of exercise 3 first)");
        check("3: predictions", 0);
        return;
    }
    printf("  a.matrix[0] = %g, *a.counter = %d\n", a.matrix[0], *a.counter);
    check("3: predicted a.matrix[0]", a.matrix[0] == PREDICT_EX3_MATRIX);
    check("3: predicted *a.counter", *a.counter == PREDICT_EX3_COUNTER);
}


/*
 * Exercise 4: works by luck
 *
 * renderer_create_obj does `renderer_t r = *(renderer_t *) self;` and then
 * creates VAOs through r.model.meshes. The VAOs still end up in the real
 * meshes. Why?
 *
 * Below are two models holding the same data. One stores a POINTER to its
 * meshes (like your model_t). The other stores the meshes INSIDE itself.
 * Both create functions take the model by value, like renderer_create_obj.
 *
 *   1. Predict which of the two checks pass. Write PASS or FAIL here:
 *        pointer model:      PASS
 *        inline-array model: PASS 
 *   2. Run it. Explain the difference in one sentence (exercise 3 is the clue):
 *
 *   The difference between the pointer model and the inline-array model is that the pointer model is being accessed directly at it's addresses, as opposed to the inline where the address of the passed in struct isn't known.
 *   
 *   3. Fix create_all_inline so it passes, without changing model_inline_t.
 *   4. create_all_ptr already passes. Would you still change it? Why? I probably would change it by passing a pointer.
 */
typedef struct {
    mesh_t *meshes;
    int count;
} model_ptr_t;

typedef struct {
    mesh_t meshes[3];
    int count;
} model_inline_t;

static void create_all_ptr(model_ptr_t m) {
    for (int i = 0; i < m.count; ++i) {
        m.meshes[i].vao = 200 + i;
    }
}

static void create_all_inline(model_inline_t* m) {
    for (int i = 0; i < m->count; ++i) {
        m->meshes[i].vao = 200 + i;
    }
}

static void ex4(void) {
    puts("Exercise 4");
    mesh_t storage[3] = {0};
    model_ptr_t p = { .meshes = storage, .count = 3 };
    create_all_ptr(p);
    check("4: pointer model got its vaos", storage[0].vao == 200 && storage[2].vao == 202);

    model_inline_t in = { .count = 3 };
    create_all_inline(&in);
    check("4: inline-array model got its vaos", in.meshes[0].vao == 200 && in.meshes[2].vao == 202);
}


/*
 * Exercise 5: "Figure out how to pass out vao"
 *
 * That's the TODO in your gl_create_line. Here is the same design in miniature.
 * fake_gen() stands in for glGenBuffers / glGenVertexArrays.
 *
 * create_line makes two IDs and loses them when it returns.
 * Change the design so every object ends up holding its own vao and vbo.
 * Questions to answer as you go:
 *   - what does create need to receive?
 *   - what does the loop in ex5 need to change? (exercise 2)
 * You'll change the struct, create_line and the loop.
 */
typedef struct object object_t;
struct object {
    void *data;            /* input for create: the vertices */
    unsigned int vao;      /* output of create */
    unsigned int vbo;      /* output of create */
    void (*create)(void *data, object_t *self);
};

static unsigned int next_id = 1;
static unsigned int fake_gen(void) {
    printf("%s: Called\n", __FUNCTION__);
    return next_id++;
}

static void create_line(void *data, object_t *self) {
    self->data = data;
    self->vbo = fake_gen();
    self->vao = fake_gen();
}

static void ex5(void) {
    puts("Exercise 5");
    float x_axis[6] = {0, 0, 0, 0.5f, 0, 0};
    float y_axis[6] = {0, 0, 0, 0, 0.5f, 0};

    object_t objects[2] = {
        { .data = x_axis, .create = create_line },
        { .data = y_axis, .create = create_line },
    };

    for (int i = 0; i < 2; ++i) {
        objects[i].create(objects[i].data, &objects[i]);
    }

    check("5: object 0 has a vao and a vbo", objects[0].vao != 0 && objects[0].vbo != 0);
    check("5: object 1 has a vao and a vbo", objects[1].vao != 0 && objects[1].vbo != 0);
    check("5: all four IDs are different",
          objects[0].vao != objects[1].vao && objects[0].vbo != objects[1].vbo &&
          objects[0].vao != objects[0].vbo && objects[1].vao != objects[1].vbo);
}


/*
 * Exercise 6: the pointer that outlives its data
 *
 * Same as `.data = x` in renderer_init: x is a local array, and the Object
 * keeps pointing at it after renderer_init returns.
 *
 *   1. Predict what the check does.
 *   2. Run `make`, then `make asan`. What does AddressSanitizer report, and on which line?
 *      (Look at the compiler warnings from `make` too.)
 *   3. Fix it so the data is still alive when it's read. There's more than one
 *      valid fix. Pick one and write its downside here:
 *
 * This one is last on purpose: under `make asan` it stops the program.
 */
static void setup_object(object_t *o) {
    float line[6] = {0, 0, 0, 0.5f, 0, 0};
    o->data = malloc(sizeof(line));
    if(o->data == NULL) {
        fprintf(stderr, "%s\n Failed to allocate bytes for o->data.", __FUNCTION__);
        exit(1);
    }

    memcpy(o->data, line, sizeof(line));
}

static void use_the_stack(void) {
    volatile float junk[64];
    for (int i = 0; i < 64; ++i) {
        junk[i] = 99.0f;
    }
    (void) junk[0];
}

static void ex6(void) {
    puts("Exercise 6");
    object_t o = {0};
    setup_object(&o);
    use_the_stack();

    float *p = o.data;
    check("6: the line's end point is still 0.5", p[3] == 0.5f);
    free(o.data);
}


int main(void) {
    ex1();
    ex2();
    ex3();
    ex4();
    ex5();
    ex6();
    printf("\n%d / %d checks passing\n", passed, total);
    return 0;
}
