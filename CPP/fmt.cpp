#include <cstdlib>
#include <fmt/base.h>
#include <fmt/format.h>

int main() {
  fmt::println("support for int : {0:d}; oct : {0:o}; bin : {0:b};", UINT_MAX);
  return EXIT_SUCCESS;
}
