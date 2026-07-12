#include <fmt/base.h>
#include <fmt/format.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <string_view>
void cat(std::string_view s1, std::string_view s2) {
  fmt::println("string: {0}, str_view: {1}", s1, s2);
  return;
}

int main() {
  const std::string s("String");
  cat(s, "fmt");
  return EXIT_SUCCESS;
}
