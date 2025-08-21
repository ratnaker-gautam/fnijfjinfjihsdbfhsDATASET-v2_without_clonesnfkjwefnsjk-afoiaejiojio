//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color codes
#define BLACK "\x1b[30m"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN "\x1b[36m"
#define WHITE "\x1b[37m"

// Define the reset code
#define RESET "\x1b[0m"

// Define the function to convert a color name to a color code
char *color_code(char *color) {
  if (strcmp(color, "black") == 0) {
    return BLACK;
  } else if (strcmp(color, "red") == 0) {
    return RED;
  } else if (strcmp(color, "green") == 0) {
    return GREEN;
  } else if (strcmp(color, "yellow") == 0) {
    return YELLOW;
  } else if (strcmp(color, "blue") == 0) {
    return BLUE;
  } else if (strcmp(color, "magenta") == 0) {
    return MAGENTA;
  } else if (strcmp(color, "cyan") == 0) {
    return CYAN;
  } else if (strcmp(color, "white") == 0) {
    return WHITE;
  } else {
    return RESET;
  }
}

// Define the function to print a string in a given color
void print_color(char *color, char *string) {
  printf("%s%s%s", color_code(color), string, RESET);
}

// Define the main function
int main() {
  // Print the string "Hello, world!" in different colors
  print_color("black", "Hello, world!\n");
  print_color("red", "Hello, world!\n");
  print_color("green", "Hello, world!\n");
  print_color("yellow", "Hello, world!\n");
  print_color("blue", "Hello, world!\n");
  print_color("magenta", "Hello, world!\n");
  print_color("cyan", "Hello, world!\n");
  print_color("white", "Hello, world!\n");

  return 0;
}