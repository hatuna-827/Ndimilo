#include "lib/File.hpp"
#include "lib/Shader.hpp"

#include <nlohmann/json.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>

using json = nlohmann::json;

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
  glViewport(0, 0, width, height);
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
  if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
  {
    glfwSetWindowShouldClose(window, true);
  }
}

int main()
{
  File file;
  Shader shader;

  // GLFWの初期化
  if (!glfwInit())
  {
    return -1;
  }

  // Windowの作成
  GLFWwindow *window = glfwCreateWindow(800, 600, "Ndimilo Renderer", nullptr, nullptr);
  if (!window)
  {
    glfwTerminate();
    return -1;
  }

  // OpenGLコンテキストを現在のスレッドに設定
  glfwMakeContextCurrent(window);

  // GLADでOpenGL関数をロード
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    return -1;
  }

  // コールバックの登録
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetKeyCallback(window, key_callback);

  // シェーダーの作成
  GLuint program = shader.createShaderProgram("shaders/vertex.vert", "shaders/fragment.frag");

  // VBO,VAOの作成
  float vertices[] = {
      -0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
      0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f};
  uint indices[] = {0, 1, 2, 3};
  GLuint VAO, VBO, EBO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(
      GL_ARRAY_BUFFER,
      sizeof(vertices),
      vertices,
      GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(
      GL_ELEMENT_ARRAY_BUFFER,
      sizeof(indices),
      indices,
      GL_STATIC_DRAW);
  glVertexAttribPointer(
      0, 3,
      GL_FLOAT, GL_FALSE,
      6 * sizeof(float),
      (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(
      1, 3,
      GL_FLOAT, GL_FALSE,
      6 * sizeof(float),
      (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
  GLint millSeconds =
      glGetUniformLocation(program, "millSeconds");
  GLint colorFilter =
      glGetUniformLocation(program, "colorFilter");

  std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

  while (!glfwWindowShouldClose(window))
  {
    // 背景色をクリア
    glClearColor(.9f, .9f, .9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(program);

    glBindVertexArray(VAO);

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    int mills = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    glUniform1f(millSeconds, mills);

    glUniform4f(
        colorFilter,
        1.0f,
        1.0f,
        1.0f,
        1.0f);

    // glDrawArrays(GL_TRIANGLES, 0, 3);

    glDrawElements(
        GL_TRIANGLE_STRIP,
        4,
        GL_UNSIGNED_INT,
        0);

    // ダブルバッファリング：描画バッファを交換
    glfwSwapBuffers(window);
    // イベントを処理
    glfwPollEvents();
  }

  // VAO,VBO,シェーダーの削除
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteProgram(program);

  // 終了処理
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}