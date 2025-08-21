//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024

// Function to convert binary to decimal
int binary_to_decimal(char binary[MAX_LENGTH]) {
  int decimal = 0;
  for (int i = 0; i < MAX_LENGTH; i++) {
    decimal += (binary[i] - '0') * pow(2, MAX_LENGTH - i - 1);
  }
  return decimal;
}

// Function to convert decimal to binary
char* decimal_to_binary(int decimal) {
  char binary[MAX_LENGTH];
  int i = 0;
  while (decimal != 0) {
    binary[i++] = decimal % 2 == 0 ? '0' : '1';
    decimal /= 2;
  }
  binary[i] = '\0';
  return binary;
}

int main() {
  // Generate a random binary number
  char binary[MAX_LENGTH] = "";
  for (int i = 0; i < MAX_LENGTH; i++) {
    binary[i] = '0' + (rand() % 2);
  }

  // Convert binary to decimal
  int decimal = binary_to_decimal(binary);

  // Print the decimal number
  printf("The decimal equivalent of the binary number is: %d\n", decimal);

  // Convert decimal to binary
  char* binary_converted = decimal_to_binary(decimal);
  printf("The binary equivalent of the decimal number is: %s\n", binary_converted);

  // Free the memory
  free(binary_converted);

  return 0;
}