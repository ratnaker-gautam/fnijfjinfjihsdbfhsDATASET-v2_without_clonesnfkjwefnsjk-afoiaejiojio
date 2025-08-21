//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Declare a function pointer to the conversion function.
  int (*convert_func)(const char *hex_string);

  // Define the conversion function for hexadecimal to decimal.
  int hex_to_dec(const char *hex_string) {
    int dec_value = 0;
    int len = strlen(hex_string);
    for (int i = 0; i < len; i++) {
      char c = hex_string[i];
      int digit;
      if (c >= '0' && c <= '9') {
        digit = c - '0';
      } else if (c >= 'A' && c <= 'F') {
        digit = c - 'A' + 10;
      } else if (c >= 'a' && c <= 'f') {
        digit = c - 'a' + 10;
      } else {
        return -1;  // Invalid character in hex string.
      }
      dec_value = dec_value * 16 + digit;
    }
    return dec_value;
  }

  // Define the conversion function for decimal to hexadecimal.
  int dec_to_hex(const char *dec_string) {
    int hex_value = 0;
    int len = strlen(dec_string);
    for (int i = 0; i < len; i++) {
      char c = dec_string[i];
      int digit;
      if (c >= '0' && c <= '9') {
        digit = c - '0';
      } else {
        return -1;  // Invalid character in decimal string.
      }
      hex_value = hex_value * 10 + digit;
    }
    char hex_chars[] = "0123456789ABCDEF";
    char hex_string[len + 1];
    int pos = len - 1;
    while (hex_value > 0) {
      int digit = hex_value % 16;
      hex_string[pos--] = hex_chars[digit];
      hex_value /= 16;
    }
    hex_string[len] = '\0';
    return hex_string;
  }

  // Get the user's input.
  char input_string[100];
  printf("Enter a hexadecimal or decimal number: ");
  scanf("%s", input_string);

  // Determine the conversion type based on the input string's format.
  int conversion_type;
  if (input_string[0] == '0' && (input_string[1] == 'x' || input_string[1] == 'X')) {
    conversion_type = 1;  // Hexadecimal to decimal
  } else {
    conversion_type = 2;  // Decimal to hexadecimal
  }

  // Assign the appropriate conversion function to the function pointer.
  switch (conversion_type) {
    case 1:
      convert_func = hex_to_dec;
      break;
    case 2:
      convert_func = dec_to_hex;
      break;
    default:
      printf("Invalid input format.\n");
      return 1;
  }

  // Perform the conversion and print the result.
  int result = convert_func(input_string);
  if (result >= 0) {
    printf("Result: %d\n", result);
  } else {
    printf("Error: Invalid input string.\n");
  }

  return 0;
}