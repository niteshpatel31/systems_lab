#include <bits/endian.h>
#include <cstdlib>
#include <endian.h>
#include <fmt/base.h>
#include <fmt/format.h>

int main() {
  fmt::println("support for int : {0:d}, oct : {0:o}, bin : {0:b},",
               static_cast<int>(LITTLE_ENDIAN));
  return EXIT_SUCCESS;
}
