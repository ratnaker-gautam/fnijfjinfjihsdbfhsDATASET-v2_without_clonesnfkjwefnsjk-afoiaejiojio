//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char input_buffer[MAX_BUFFER_SIZE];
  char output_buffer[MAX_BUFFER_SIZE];

  // Get the input from the user
  printf("Enter a hexadecimal number: ");
  fgets(input_buffer, MAX_BUFFER_SIZE, stdin);

  // Convert the input to uppercase
  for (int i = 0; input_buffer[i] != '\0'; i++) {
    if (input_buffer[i] >= 'a') {
      input_buffer[i] -= 32;
    }
  }

  // Validate the input
  if (!is_valid_hex(input_buffer)) {
    printf("Invalid input.\n");
    return 1;
  }

  // Convert the input to hexadecimal
  convert_hex(input_buffer, output_buffer);

  // Print the output
  printf("Converted hexadecimal number: ");
  printf("%s\n", output_buffer);

  return 0;
}

int is_valid_hex(char *buffer) {
  for (int i = 0; buffer[i] != '\0'; i++) {
    if (!((buffer[i] >= 'a' && buffer[i] <= 'f') || (buffer[i] >= 'A' && buffer[i] <= 'F') || (buffer[i] >= '0' && buffer[i] <= '9'))) {
      return 0;
    }
  }

  return 1;
}

void convert_hex(char *input, char *output) {
  int input_length = 0;
  int output_length = 0;

  // Calculate the input length
  for (int i = 0; input[i] != '\0'; i++) {
    input_length++;
  }

  // Calculate the output length
  output_length = (input_length + 1) / 2;

  // Allocate memory for the output
  output = malloc(output_length * sizeof(char));

  // Convert the input to hexadecimal
  for (int i = 0; i < input_length; i++) {
    int digit = input[i] - '0';
    int hex_digit = digit / 16;
    int remainder = digit % 16;

    output[hex_digit] = 'a' + remainder;
  }

  // Add a null terminator to the output
  output[output_length - 1] = '\0';
}