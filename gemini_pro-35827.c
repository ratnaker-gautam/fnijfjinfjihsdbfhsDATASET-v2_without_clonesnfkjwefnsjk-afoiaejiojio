//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: unmistakable
#include <stdio.h>

int main() {
  // Initialize variables
  int a = 0xF0F0;
  int b = 0x0F0F;

  // Bitwise AND operation
  int c = a & b; // 0x0808
  printf("Bitwise AND: %x\n", c);

  // Bitwise OR operation
  int d = a | b; // 0xFF0F
  printf("Bitwise OR: %x\n", d);

  // Bitwise XOR operation
  int e = a ^ b; // 0xF807
  printf("Bitwise XOR: %x\n", e);

  // Bitwise NOT operation
  int f = ~a; // 0x0F0F
  printf("Bitwise NOT: %x\n", f);

  // Bitwise left shift operation
  int g = (a << 4); // 0xF00F
  printf("Bitwise left shift: %x\n", g);

  // Bitwise right shift operation
  int h = (a >> 4); // 0x0F0F
  printf("Bitwise right shift: %x\n", h);

  // Bitwise assignment operations
  a &= b; // 0x0808
  printf("Bitwise assignment AND: %x\n", a);

  b |= c; // 0x080F
  printf("Bitwise assignment OR: %x\n", b);

  c ^= d; // 0xF707
  printf("Bitwise assignment XOR: %x\n", c);

  // Bitwise conditionals
  int condition = (a != b) && (b != c); // true
  printf("Bitwise conditional AND: %d\n", condition);

  condition = (a == b) || (b == c); // false
  printf("Bitwise conditional OR: %d\n", condition);

  return 0;
}