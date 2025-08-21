//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BINARY_PREFIX "0b"
#define BINARY_POSTFIX ""

// Function to convert decimal to binary
uint64_t decimalToBinary(uint64_t dec) {
  uint64_t binary = 0;
  while (dec != 0) {
    binary = (binary * 2) + (dec % 2);
    dec /= 2;
  }
  return binary;
}

// Function to convert hexadecimal to binary
uint64_t hexadecimalToBinary(uint64_t hex) {
  uint64_t binary = 0;
  for (int i = 0; i < 16; i++) {
    binary = (binary * 2) + (hex & 0x01);
    hex >>= 1;
  }
  return binary;
}

// Function to convert binary to decimal
uint64_t binaryToDecimal(uint64_t bin) {
  uint64_t dec = 0;
  while (bin != 0) {
    dec = (dec * 2) + (bin % 2);
    bin >>= 1;
  }
  return dec;
}

// Function to convert binary to hexadecimal
uint64_t binaryToHexadecimal(uint64_t bin) {
  uint64_t hex = 0;
  for (int i = 0; i < 16; i++) {
    hex = (hex * 2) + (bin & 0x01);
    bin >>= 1;
    if (i < 10) {
      hex = hex * 16 + (hex & 0x01);
    }
  }
  return hex;
}

int main() {
  // Example usage
  uint64_t dec = 42;
  uint64_t bin = decimalToBinary(dec);
  printf("Decimal: %llu\n", dec);
  printf("Binary: %llu\n", bin);

  dec = 0x2A;
  bin = hexadecimalToBinary(dec);
  printf("Hexadecimal: %llu\n", dec);
  printf("Binary: %llu\n", bin);

  dec = bin;
  bin = binaryToDecimal(dec);
  printf("Binary: %llu\n", dec);
  printf("Decimal: %llu\n", bin);

  dec = bin;
  bin = binaryToHexadecimal(dec);
  printf("Binary: %llu\n", dec);
  printf("Hexadecimal: %llu\n", bin);

  return 0;
}