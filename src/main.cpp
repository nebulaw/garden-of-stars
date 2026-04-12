#include "Application.h"

#include <cstdio>
#include <exception>

int main() {
  try {
    Application app;
    return app.run();
  } catch (const std::exception &ex) {
    std::fprintf(stderr, "%s\n", ex.what());
    return 1;
  }
}

// #include <exception>
// #include <stdio.h>
// #include <math.h>
//
// #include <glad/glad.h>
// #include <GLFW/glfw3.h>
//
// #include "Shader.h"
//
// void process_input(GLFWwindow *window);
// void framebuffer_size_callback(GLFWwindow *window, int width, int height);
//
// // in vertices we can store other attributes too now
// float vertices[] = {
//     0.0f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, // top middle
//     -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // bottom left
//     0.5f,  -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom right
// };
//
// unsigned int indices[] = {0, 1, 2};
//
// // I have added color attribute for each vertex so we have to reconfigure
// // vertex buffer
// // vertices:   [vertex1    ][vertex2    ][vertex3    ]
// // attributes: [x y z r g b][x y z r g b][x y z r g b]
// //             ^ ^ ^ ^
// // layout      0 4 8 12
// // position offset is 0
// // color offset becomes 12
// // stride here -----------> 24
// // so in this case the position attribute starts at 0 in each vertex
// // and the size of the attribute is 3
//
// int main() {
//   if (!glfwInit()) {
//     printf("Failed to initialize GLFW\n");
//     return -1;
//   }
//
//   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
//   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
//   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
//   glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
//
//   GLFWwindow *window = glfwCreateWindow(400, 280, "Aleph", NULL, NULL);
//   if (window == NULL) {
//     printf("Failed to create GLFW window\n");
//     glfwTerminate();
//     return -1;
//   }
//
//   glfwMakeContextCurrent(window);
//   glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
//
//   if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
//     printf("Failed to initialize GLAD\n");
//     return -1;
//   }
//
//   int fbw, fbh;
//   glfwGetFramebufferSize(window, &fbw, &fbh);
//   framebuffer_size_callback(window, fbw, fbh);
//
//   {
//     unsigned int VAO;
//     unsigned int VBO;
//     unsigned int EBO;
//     glGenVertexArrays(1, &VAO);
//     glGenBuffers(1, &VBO);
//     glGenBuffers(1, &EBO);
//
//     glBindVertexArray(VAO);
//
//     // copy vertices array in a buffer for OpenGL to use
//     glBindBuffer(GL_ARRAY_BUFFER, VBO);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices,
//     GL_STATIC_DRAW);
//     // copy element array buffer
//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
//                  GL_STATIC_DRAW);
//     // this is now the position attribute
//     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
//                           (void *)0);
//     glEnableVertexAttribArray(0);
//     // now color attribute
//     glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
//                           (void *)(3 * sizeof(float)));
//     glEnableVertexAttribArray(1);
//
//     // shader usage
//     Shader shader("assets/shaders/triangle_vertex.vert",
//                   "assets/shaders/triangle_fragment.frag");
//
//     while (!glfwWindowShouldClose(window)) {
//       // process some input
//       process_input(window);
//
//       if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
//         try {
//           shader.reload();
//         } catch (const std::exception &ex) {
//           printf("Reload failed: %s\n", ex.what());
//         }
//       }
//
//       // clear the screen
//       glClearColor(0.20f, 0.1f, 0.4f, 1.0f);
//       glClear(GL_COLOR_BUFFER_BIT);
//
//       shader.use();
//       glBindVertexArray(VAO);
//       glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);
//
//       glfwSwapBuffers(window);
//       glfwPollEvents();
//     }
//
//     // clean up
//     glDeleteVertexArrays(1, &VAO);
//     glDeleteBuffers(1, &VBO);
//     glDeleteBuffers(1, &EBO);
//   }
//
//   glfwDestroyWindow(window);
//   glfwTerminate();
//   return 0;
// }
//
// void framebuffer_size_callback(GLFWwindow *, int width, int height) {
//   glViewport(0, 0, width, height);
// }
//
// void process_input(GLFWwindow *window) {
//   if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS ||
//       glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
//     glfwSetWindowShouldClose(window, 1);
//   }
// }
