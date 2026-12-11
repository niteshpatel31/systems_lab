#include <cstdlib>
#include <fmt/base.h>

#include <assert.h>

void check_assert(const char *s) {
  fmt::println("msg check");
  static_assert(8 <= sizeof(s), "sizeof short is too small;");
  // assert(4 <= sizeof(short));
}

int main() {
  check_assert("ssaldfkjlk");
  // check_assert(nullptr);
  return EXIT_SUCCESS;
}
