#include <cstdlib>
#include <fmt/base.h>

template <typename T>

auto mul(T a, T b) -> double {
  return a * b;
}

auto add(int a, int n) -> int { return a + n; }

int main() {
  fmt::println("{}", mul(1, 82));
  return EXIT_SUCCESS;
}
