#include<iostream>

int main (int argc, char *argv[]) {
  std::string word;
  int cnt{97}, idx{3};
  for (size_t i = 0; i < 1000; i++) {
    cnt=97 + cnt%idx;
    word = "";
    for (int j = 9; j >= 0; j--) {
      word += (cnt%3==0)? char(cnt) : (cnt%2==0)?char(cnt-32):cnt-40; 
      cnt++;
    }
    idx = (idx <= 23) ? idx ++: 0;
    std::cout<<word<<'\n';
  }
  return EXIT_SUCCESS;
}
