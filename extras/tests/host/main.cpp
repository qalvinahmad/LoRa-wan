/* Runs one sketch: setup() once, then loop() HOST_LOOPS times. */
#include HOST_SKETCH

int main() {
  setup();
  for (int i = 0; i < HOST_LOOPS; i++) loop();
  return 0;
}
