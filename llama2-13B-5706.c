//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the number of bits for the binary representation
#define BITS 32

// Define the maximum value that can be converted
#define MAX_VALUE (1 << BITS)

// Define a function to convert a number to binary
void toBinary(int value) {
  char binary[BITS];
  int i = 0;

  // Loop until the value is 0
  while (value != 0) {
    // Get the last bit of the value
    int bit = value % 2;

    // Add the bit to the binary representation
    binary[i++] = bit + '0';

    // Shift the value to the next bit
    value /= 2;
  }

  // Reverse the binary representation
  reverse(binary, BITS);

  // Print the binary representation
  printf("%s\n", binary);
}

// Define a function to reverse a string
void reverse(char *str, int len) {
  int i = 0;
  int j = len - 1;

  // Loop until the end of the string
  while (i < j) {
    // Swap the characters
    char temp = str[i];
    str[i] = str[j];
    str[j] = temp;

    // Increment the indices
    i++;
    j--;
  }
}

int main() {
  int value;

  // Ask the user for a number
  printf("Enter a number: ");
  scanf("%d", &value);

  // Convert the number to binary
  toBinary(value);

  return 0;
}