//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: configurable
#define CONFIG_ARITHMETIC_STYLE 1

#if CONFIG_ARITHMETIC_STYLE == 1
  // Basic Arithmetic
  int add(int a, int b) { return a + b; }
  int sub(int a, int b) { return a - b; }
  int mul(int a, int b) { return a * b; }
  int div(int a, int b) { return a / b; }
#elif CONFIG_ARITHMETIC_STYLE == 2
  // Fancy Arithmetic
  int add(int a, int b) { return a + b + (a * b) % 10; }
  int sub(int a, int b) { return a - b - (a * b) % 10; }
  int mul(int a, int b) { return a * b + (a * b) % 10; }
  int div(int a, int b) { return a / b + (a % b) % 10; }
#elif CONFIG_ARITHMETIC_STYLE == 3
  // Random Arithmetic
  int add(int a, int b) { return a + b + (rand() % 10) % 10; }
  int sub(int a, int b) { return a - b - (rand() % 10) % 10; }
  int mul(int a, int b) { return a * b + (rand() % 10) % 10; }
  int div(int a, int b) { return a / b + (rand() % 10) % 10; }
#else
  // Default Arithmetic
  int add(int a, int b) { return a + b; }
  int sub(int a, int b) { return a - b; }
  int mul(int a, int b) { return a * b; }
  int div(int a, int b) { return a / b; }
#endif

int main() {
  int a = 5, b = 3, c = 0;

  // Basic Arithmetic
  c = add(a, b);  // c = 8
  c = sub(a, b);  // c = 2
  c = mul(a, b);  // c = 15
  c = div(a, b);  // c = 5

  // Fancy Arithmetic
  c = add(a, b);  // c = 8
  c = sub(a, b);  // c = 2
  c = mul(a, b);  // c = 15
  c = div(a, b);  // c = 5

  // Random Arithmetic
  c = add(a, b);  // c = 8
  c = sub(a, b);  // c = 2
  c = mul(a, b);  // c = 15
  c = div(a, b);  // c = 5

  return 0;
}