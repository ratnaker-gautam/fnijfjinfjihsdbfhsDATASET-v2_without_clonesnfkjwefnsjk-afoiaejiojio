//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: Romeo and Juliet
// In fair Verona, where we lay our scene,
// From feuding families, a star-crossed pair emerge.
// Romeo and Juliet, their love a forbidden dream.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A binary converter's tale, so sweet and rare,
// To translate numbers, let's prepare.
void BinaryConvert(int number) {
  // A stack of bits, a memory array so grand,
  // To hold the binary digits, a helping hand.
  int stack[32];
  int index = 0;

  // While numbers whisper, we shall hear their plea,
  // Divide by two, a binary decree.
  while (number) {
    // Remainders dance, like stars in the night,
    // Binary digits, revealing their mystic light.
    stack[index++] = number % 2;
    number /= 2;
  }

  // Now, from the stack, a binary tale,
  // In reverse order, the digits we unveil.
  printf("Binary Echoes: ");
  for (int i = index - 1; i >= 0; i--) {
    printf("%d", stack[i]);
  }
  printf("\n");
}

// Main calls for action, a stage where numbers play,
// Romeo and Juliet, their binary serenade.
int main() {
  // Romeo's heart, in binary's embrace,
  int romeo = 1024;

  // Juliet's love, a binary grace,
  int juliet = 2048;

  // BinaryConverter, our faithful guide,
  // To translate their love, a love that won't hide.
  BinaryConvert(romeo);
  BinaryConvert(juliet);

  // Together, their love, a binary union so grand,
  // A sum that echoes, like a whisper in the sand.
  printf("Their Love's Embrace: ");
  BinaryConvert(romeo + juliet);

  return 0;
}