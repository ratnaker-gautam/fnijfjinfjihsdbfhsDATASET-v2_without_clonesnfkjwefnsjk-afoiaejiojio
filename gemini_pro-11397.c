//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: medieval
// A Hexadecimal Converter of Medieval Renown

// Forsooth, this program shall convert a number from its hexadecimal form to its decimal equivalent.

#include <stdio.h>
#include <stdlib.h>

// A table of hexadecimal digits and their corresponding decimal values.
const int hex_digits[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

// A function to convert a single hexadecimal digit to its decimal equivalent.
int hex_to_decimal(char hex_digit) {
  // Check if the hexadecimal digit is valid.
  if (hex_digit < '0' || hex_digit > 'f') {
    return -1;
  }

  // Convert the hexadecimal digit to its decimal equivalent.
  if (hex_digit >= '0' && hex_digit <= '9') {
    return hex_digits[hex_digit - '0'];
  } else {
    return hex_digits[hex_digit - 'a' + 10];
  }
}

// A function to convert a hexadecimal number to its decimal equivalent.
int hex_to_decimal_number(const char *hex_number) {
  // Initialize the decimal value to 0.
  int decimal_value = 0;

  // Loop through the hexadecimal number and convert each digit to its decimal equivalent.
  for (int i = 0; hex_number[i] != '\0'; i++) {
    // Get the decimal equivalent of the current hexadecimal digit.
    int decimal_digit = hex_to_decimal(hex_number[i]);

    // If the hexadecimal digit is invalid, return -1.
    if (decimal_digit == -1) {
      return -1;
    }

    // Multiply the decimal value by 16 and add the decimal equivalent of the current hexadecimal digit.
    decimal_value = decimal_value * 16 + decimal_digit;
  }

  // Return the decimal value.
  return decimal_value;
}

// The main function.
int main() {
  // Initialize the hexadecimal number.
  const char *hex_number = "a1b2c3";

  // Convert the hexadecimal number to its decimal equivalent.
  int decimal_value = hex_to_decimal_number(hex_number);

  // If the hexadecimal number is invalid, print an error message.
  if (decimal_value == -1) {
    printf("Invalid hexadecimal number.\n");
  } else {
    // Print the decimal value.
    printf("Decimal value: %d\n", decimal_value);
  }

  return 0;
}