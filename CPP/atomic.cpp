#include <fmt/base.h>
using ull = unsigned long long;
typedef unsigned long long ul;
typedef struct {
  void print() { fmt::println("Student"); }
  int age;
} student, sex;

sex s;

int main() {
  static constexpr ull x{45};
  fmt::println("{}", s.age);
  return 0;
}
