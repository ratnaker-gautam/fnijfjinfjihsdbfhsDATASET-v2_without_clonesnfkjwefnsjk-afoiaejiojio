//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Recursively convert a date string to a numeric value.
int date_to_number(char *date_string, int date_index, int number) {
  // If we have reached the end of the date string, return the number.
  if (date_string[date_index] == '\0') {
    return number;
  }

  // Get the next character from the date string.
  char character = date_string[date_index];

  // If the character is a digit, add it to the number.
  if (character >= '0' && character <= '9') {
    number = number * 10 + (character - '0');
  }

  // Recursively convert the rest of the date string.
  number = date_to_number(date_string, date_index + 1, number);

  // Return the number.
  return number;
}

// Recursively convert a number to a date string.
char *number_to_date(int number, int date_index, char *date_string) {
  // If we have reached the end of the number, return the date string.
  if (number == 0) {
    date_string[date_index] = '\0';
    return date_string;
  }

  // Get the last digit of the number.
  int digit = number % 10;

  // Add the digit to the date string.
  date_string[date_index] = digit + '0';

  // Recursively convert the rest of the number.
  number = number / 10;
  date_string = number_to_date(number, date_index + 1, date_string);

  // Return the date string.
  return date_string;
}

int main() {
  // Create a date string.
  char date_string[] = "2020-01-01";

  // Convert the date string to a number.
  int number = date_to_number(date_string, 0, 0);

  // Convert the number to a date string.
  char new_date_string[11];
  number_to_date(number, 0, new_date_string);

  // Print the new date string.
  printf("%s\n", new_date_string);

  return 0;
}