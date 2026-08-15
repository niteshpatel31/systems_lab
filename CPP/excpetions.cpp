#include <algorithm>
#include <bits/stdc++.h>
#include <cstddef>
#include <fmt/base.h>
#include <fmt/format.h>

template <typename T> class Vector {
private:
  T *m_data;
  size_t m_size;
  size_t m_capacity;

public:
  Vector() {}
  Vector(const size_t size)
      : m_size{size}, m_capacity{size}, m_data{new T[size]} {}
  Vector(const Vector &v) {
    m_size = v.m_size;
    m_capacity = v.m_capacity;
    delete[] m_data;
    m_data = new T[m_size];

    T *it{begin()};
    for (const T x : v)
      *it++ = x;
  }
  Vector(Vector &&v) {
    m_data = v.m_data;
    m_capacity = v.m_capacity;
    m_size = v.m_size;
    delete v;
  }

  size_t size() const noexcept { return m_size; }
  size_t capacity() const noexcept { return m_capacity; }
  T *begin() const noexcept { return m_data; }
  T *end() const noexcept { return begin() + size(); }

  void reserve(size_t size) {}
};

int main() {
  Vector<int> v1(123);
  const int *b_v1{v1.begin()};
  fmt::println("capacity : ", v1.capacity());
  Vector<int> v2(v1);
  return EXIT_SUCCESS;
}
