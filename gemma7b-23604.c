//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int convert_hex_to_dec(char hex_digit) {
  switch (hex_digit) {
    case 'a':
    case 'b':
    case 'c':
    case 'd':
    case 'e':
    case 'f':
      return hex_digit - 'a' + 10;
    default:
      return (hex_digit - '0') * 16;
  }
}

int main() {
  char input_buffer[MAX_BUFFER_SIZE];
  int input_length = 0;
  char output_buffer[MAX_BUFFER_SIZE];
  int output_length = 0;

  printf("Enter a hexadecimal number: ");
  getline(input_buffer, MAX_BUFFER_SIZE, stdin);

  input_length = strlen(input_buffer);

  for (int i = 0; i < input_length; i++) {
    char hex_digit = input_buffer[i];

    if (hex_digit >= 'a' && hex_digit <= 'f') {
      int decimal_value = convert_hex_to_dec(hex_digit);
      output_buffer[output_length++] = decimal_value;
    } else if (hex_digit >= '0' && hex_digit <= '9') {
      int decimal_value = (hex_digit - '0') * 16;
      output_buffer[output_length++] = decimal_value;
    } else {
      printf("Invalid input. Please try again.\n");
      return 1;
    }
  }

  output_buffer[output_length] = '\0';

  printf("Hexadecimal number: %s\n", input_buffer);
  printf("Decimal number: %s\n", output_buffer);

  return 0;
}