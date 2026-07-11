#include "ui/ui.cpp"
int main() {
  ui::UI &ui{ui::UI::getInstace()};
  ui.Loop();
  return EXIT_SUCCESS;
}
