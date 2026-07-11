#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <fmt/base.h>
#include <fmt/format.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <stdexcept>

namespace ui {

class UI {
private:
  UI() {}
  ~UI() {}
  static void glfw_error_callback(int error, const char *description) {
    fmt::println("GLFW ERROR {0}: {1};", error, description);
  }

  void cleanup() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
  }

  char *glsl_version{nullptr};
  std::string ApplicationName{"Application"};
  float main_scale{
      ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor())};
  ImVec2 SCREENSIZE{720.0f, 600.0f};
  GLFWwindow *window{
      glfwCreateWindow(SCREENSIZE.x * main_scale, SCREENSIZE.y *main_scale,
                       ApplicationName.c_str(), nullptr, nullptr)};
  ImGuiIO &io{ImGui::GetIO()};
  ImGuiStyle &style{ImGui::GetStyle()};

  ImVec4 clear_color{0.45f, 0.55f, 0.60f, 1.00f};

public:
  UI(const UI &) = delete;
  void operator=(const UI &) = delete;
  static UI &getInstace() {
    static UI instance;
    return instance;
  }

  void Loop() {
    glfwSetErrorCallback(UI::glfw_error_callback);
    if (!glfwInit())
      throw std::runtime_error("ERR : GLFW not Initialized");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);

    if (!window)
      throw std::runtime_error("ERR : Window is not Initialized");

    // Setup
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;
    style.FontSizeBase = 40.0f;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // main loop
    io.IniFilename = nullptr;
    while (!glfwWindowShouldClose(window)) {
      glfwPollEvents();
      if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0) {
        ImGui_ImplGlfw_Sleep(10);
        continue;
      }

      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplGlfw_NewFrame();
      ImGui::NewFrame();

      // all code goes here need controllers

      ImGuiViewport *viewport{ImGui::GetMainViewport()};
      ImGui::SetNextWindowPos(viewport->Pos);
      ImGui::SetNextWindowSize(viewport->Size);

      // Application Window
      ImGui::Begin("Home", nullptr, 31); // ImGuiWindowFlags_*YourFlag*
      ImGui::LabelText("Currency Calculator", " ");

      if (ImGui::Button("Quit", ImVec2{100, 40}))
        cleanup();
      ImGui::ArrowButton("Fetch Data", ImGuiDir::ImGuiDir_Right);
      ImGui::End();
      ImGui::Render();
      int display_w{}, display_h{};
      glfwGetFramebufferSize(window, &display_w, &display_h);
      glViewport(0, 0, display_w, display_h);
      glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w,
                   clear_color.z * clear_color.w, clear_color.w);
      glClear(GL_COLOR_BUFFER_BIT);
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

      glfwSwapBuffers(window);
    }
    cleanup();
  }
};

} // namespace ui
