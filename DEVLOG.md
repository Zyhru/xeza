## 11/25/2026

- I was able to draw the the world axes with my gl_debug_line() and renderer_draw_line() function call.
- I changed the position of the camera so that I view the world axises a lot better
- I learned that gl* calls don't go straight to the GPU. They're function calls into the OpenGL driver, which runs on the CPU. glBufferData copies my bytes into the driver, the driver uploads them to VRAM later, and draw calls only record commands that get sent to the GPU in a batch at glfwSwapBuffers. Animations of this are in docs/vao-vbo.html and docs/opengl-overview.html.
- I removed the per-mesh model matrix. .obj files have no per-mesh transforms, so it was always identity, and the init loop was setting it on a copy of the mesh anyway (same pass-by-value bug as my old vec3_normalize).
- I started a render object list: an Object struct with create and draw function pointers, so render() can become one loop. Still in progress.

Next:
- Give create a pointer to the Object so it can store the vao, vbo and ebo (this also fixes the copies in the create loop and renderer_create_obj).
- Fix gl_create_line: glGenVertexArrays writes into vbo.
- Decide: one Object per mesh, or one Object for the whole model with its own draw.
- Store the model matrix in the Object (or a pointer to it) instead of the mvp.
