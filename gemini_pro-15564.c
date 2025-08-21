//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: surprised
#include <stdio.h>

int main() {
  // 😮 Bitwise operators are so cool!

  // 🤯 Left shift operator (<<)
  // Shifts bits to the left, adding 0s on the right
  int num = 1;  // Binary representation: 00000001
  printf("num << 2: %d (Binary: ", num << 2);  // Shifts 2 bits left
  for (int i = 7; i >= 0; i--) {
    printf("%d", (num << 2) & (1 << i) ? 1 : 0);
  }
  printf(")\n");

  // 🤯 Right shift operator (>>)
  // Shifts bits to the right, adding 0s (or 1s for sign extension) on the left
  num = -1;  // Binary representation: 11111111
  printf("num >> 2: %d (Binary: ", num >> 2);  // Shifts 2 bits right
  for (int i = 7; i >= 0; i--) {
    printf("%d", (num >> 2) & (1 << i) ? 1 : 0);
  }
  printf(")\n");

  // 🤯 Bitwise AND operator (&)
  // Compares bits pairwise, resulting in 1 only if both bits are 1
  num = 5;  // Binary representation: 0101
  int mask = 3;  // Binary representation: 011
  printf("num & mask: %d (Binary: ", num & mask);
  for (int i = 7; i >= 0; i--) {
    printf("%d", (num & mask) & (1 << i) ? 1 : 0);
  }
  printf(")\n");

  // 🤯 Bitwise OR operator (|)
  // Compares bits pairwise, resulting in 1 if at least one bit is 1
  num = 5;  // Binary representation: 0101
  mask = 3;  // Binary representation: 011
  printf("num | mask: %d (Binary: ", num | mask);
  for (int i = 7; i >= 0; i--) {
    printf("%d", (num | mask) & (1 << i) ? 1 : 0);
  }
  printf(")\n");

  // 🤯 Bitwise XOR operator (^)
  // Compares bits pairwise, resulting in 1 if the bits are different
  num = 5;  // Binary representation: 0101
  mask = 3;  // Binary representation: 011
  printf("num ^ mask: %d (Binary: ", num ^ mask);
  for (int i = 7; i >= 0; i--) {
    printf("%d", (num ^ mask) & (1 << i) ? 1 : 0);
  }
  printf(")\n");

  // 🤯 Bitwise NOT operator (~)
  // Flips all the bits in a number
  num = 5;  // Binary representation: 0101
  printf("~num: %d (Binary: ", ~num);
  for (int i = 7; i >= 0; i--) {
    printf("%d", (~num) & (1 << i) ? 1 : 0);
  }
  printf(")\n");

  return 0;
}