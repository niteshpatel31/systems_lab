#include <fmt/base.h>
#include <fmt/format.h>

typedef union data {
  int num;
  int *ptr;
  short x;
  std::byte n;
  char c;

  data(int num = 1) : num{num} {}

  data &operator++() {
    ++this->num;
    return *this;
  }

  data operator++(int) {
    const data temp{*this};
    ++this->num;
    return temp;
  }

} DATA, _data, Data, __DATA__;

#include <iostream>
#define endl '\n'

int main() {
  DATA a;
  a.num = 80;
  std::cout << a.num << endl;
  ++a;
  std::cout << (int)a.num << endl;
  std::cout << a++.num << endl;
  std::cout << a.ptr << endl;
  return EXIT_SUCCESS;
}
