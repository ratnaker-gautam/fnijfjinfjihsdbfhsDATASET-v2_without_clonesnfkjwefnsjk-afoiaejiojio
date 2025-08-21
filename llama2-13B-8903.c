//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_DIGITS 16

// Define the possible binary conversions
#define BINARY_CONVERSION_DECIMAL 1
#define BINARY_CONVERSION_HEXADECIMAL 2
#define BINARY_CONVERSION_OCTAL 3
#define BINARY_CONVERSION_BINARY 4

// Define the current conversion mode
int conversion_mode = BINARY_CONVERSION_DECIMAL;

// Define the input and output buffers
char input_buffer[MAX_BUFFER_SIZE];
char output_buffer[MAX_BUFFER_SIZE];

// Define the current input position
int input_position = 0;

// Define the current output position
int output_position = 0;

// Function to convert a binary number to decimal
void decimal_conversion(int binary_number) {
  int i;
  for (i = 0; i < MAX_DIGITS; i++) {
    output_buffer[output_position++] = (binary_number % 2) + '0';
    binary_number /= 2;
  }
}

// Function to convert a binary number to hexadecimal
void hexadecimal_conversion(int binary_number) {
  int i;
  for (i = 0; i < MAX_DIGITS; i++) {
    output_buffer[output_position++] = (binary_number % 16) + '0';
    binary_number /= 16;
  }
}

// Function to convert a binary number to octal
void octal_conversion(int binary_number) {
  int i;
  for (i = 0; i < MAX_DIGITS; i++) {
    output_buffer[output_position++] = (binary_number % 8) + '0';
    binary_number /= 8;
  }
}

// Function to convert a binary number to binary
void binary_conversion(int binary_number) {
  int i;
  for (i = 0; i < MAX_DIGITS; i++) {
    output_buffer[output_position++] = (binary_number & 1) + '0';
    binary_number >>= 1;
  }
}

int main() {
  // Welcome the noble user
  printf("Hail, brave knight! Welcome to the Binary Converter Castle!\n");

  // Ask the user for the input binary number
  printf("Pray tell, what be thy binary number? ");
  fgets(input_buffer, MAX_BUFFER_SIZE, stdin);

  // Check if the input is valid
  if (input_buffer[0] == '\0') {
    printf("Alas, thy input be empty! Fare thee well, brave knight!\n");
    return 1;
  }

  // Convert the input binary number to the desired format
  switch (conversion_mode) {
    case BINARY_CONVERSION_DECIMAL:
      decimal_conversion(strtol(input_buffer, NULL, 2));
      break;
    case BINARY_CONVERSION_HEXADECIMAL:
      hexadecimal_conversion(strtol(input_buffer, NULL, 2));
      break;
    case BINARY_CONVERSION_OCTAL:
      octal_conversion(strtol(input_buffer, NULL, 2));
      break;
    case BINARY_CONVERSION_BINARY:
      binary_conversion(strtol(input_buffer, NULL, 2));
      break;
    default:
      printf("Fie upon thee, brave knight! Unknown conversion mode encountered!\n");
      return 1;
  }

  // Print the output
  printf("Huzzah! Thy binary number be converted thusly:\n%s\n", output_buffer);

  // Ask the user if they wouldst like to convert another binary number
  printf("Doth thou have another binary number to convert? (y/n): ");
  char response = getchar();
  if (response == 'y' || response == 'Y') {
    printf("Verily, brave knight! Pray tell thy next binary number:\n");
  } else {
    printf("Fare thee well, brave knight! May thy binary numbers be ever converted!\n");
    return 0;
  }

  return 0;
}