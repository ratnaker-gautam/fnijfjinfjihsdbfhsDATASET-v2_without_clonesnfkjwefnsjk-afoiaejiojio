//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: scientific
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define BINARY_BASE 2
#define BINARY_CHAR '0'
#define OCTAL_CHAR '0'
#define HEXADECIMAL_CHAR '0'

// Function to convert binary to decimal
int binary_to_decimal(uint32_t binary) {
  int decimal = 0;
  while (binary != 0) {
    decimal += (binary % BINARY_BASE) * pow(BINARY_BASE, (int)floor(log2(BINARY_BASE)));
    binary /= BINARY_BASE;
  }
  return decimal;
}

// Function to convert decimal to binary
uint32_t decimal_to_binary(int decimal) {
  uint32_t binary = 0;
  while (decimal != 0) {
    binary = (binary * BINARY_BASE) + (decimal % BINARY_BASE);
    decimal /= BINARY_BASE;
  }
  return binary;
}

// Function to convert octal to decimal
int octal_to_decimal(uint32_t octal) {
  int decimal = 0;
  while (octal != 0) {
    decimal += (octal % 8) * pow(8, (int)floor(log2(8)));
    octal /= 8;
  }
  return decimal;
}

// Function to convert decimal to octal
uint32_t decimal_to_octal(int decimal) {
  uint32_t octal = 0;
  while (decimal != 0) {
    octal = (octal * 8) + (decimal % 8);
    decimal /= 8;
  }
  return octal;
}

// Function to convert hexadecimal to decimal
int hexadecimal_to_decimal(uint32_t hexadecimal) {
  int decimal = 0;
  while (hexadecimal != 0) {
    decimal += (hexadecimal % 16) * pow(16, (int)floor(log2(16)));
    hexadecimal /= 16;
  }
  return decimal;
}

// Function to convert decimal to hexadecimal
uint32_t decimal_to_hexadecimal(int decimal) {
  uint32_t hexadecimal = 0;
  while (decimal != 0) {
    hexadecimal = (hexadecimal * 16) + (decimal % 16);
    decimal /= 16;
  }
  return hexadecimal;
}

int main() {
  uint32_t binary = 11101010;
  int decimal = binary_to_decimal(binary);
  printf("Binary: %08x\n", binary);
  printf("Decimal: %d\n", decimal);

  uint32_t octal = decimal_to_octal(decimal);
  printf("Octal: %08o\n", octal);

  uint32_t hexadecimal = decimal_to_hexadecimal(decimal);
  printf("Hexadecimal: %016x\n", hexadecimal);

  return 0;
}