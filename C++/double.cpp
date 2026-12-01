#include <cstdint>
#include <cstdlib>
#include <fmt/base.h>
#include <fmt/format.h>

auto square(float num) { return num * num; }

int main() {
  fmt::println("{}", 897979U + 4294967295U);
  return EXIT_SUCCESS;
}
