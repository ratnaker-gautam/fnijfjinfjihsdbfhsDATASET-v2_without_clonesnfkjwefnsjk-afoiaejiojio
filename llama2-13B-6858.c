//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: accurate
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BINARY_DIGITS 8
#define BINARY_BASE 2

// Function to convert a decimal number to binary
void dec2bin(int num, char *bin) {
  int i = 0;
  while (num != 0) {
    bin[i] = num % BINARY_BASE + '0';
    num /= BINARY_BASE;
    i++;
  }
  bin[i] = '\0';
}

// Function to convert a binary number to decimal
void bin2dec(char *bin, int *dec) {
  int i = 0;
  *dec = 0;
  while (bin[i] != '\0') {
    *dec *= BINARY_BASE;
    *dec += (bin[i] - '0');
    i++;
  }
}

int main() {
  int num = 123; // Decimal number to convert
  char bin[BINARY_DIGITS]; // Binary representation of num
  int dec = 0; // Decimal representation of num

  // Convert num to binary
  dec2bin(num, bin);

  // Print the binary representation of num
  printf("Binary representation of %d: %s\n", num, bin);

  // Convert bin to decimal
  bin2dec(bin, &dec);

  // Print the decimal representation of num
  printf("Decimal representation of %s: %d\n", bin, dec);

  return 0;
}