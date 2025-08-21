//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Color codes
#define BLACK "\033[0;30m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"

// Reset color code
#define RESET "\033[0m"

// Function to convert a hex color code to RGB
void hex_to_rgb(char *hex, int *r, int *g, int *b) {
  // Check if the hex code is valid
  if (strlen(hex) != 6) {
    fprintf(stderr, "Invalid hex color code: %s\n", hex);
    exit(1);
  }

  // Convert the hex code to an integer
  int hex_value = strtol(hex, NULL, 16);

  // Extract the RGB values from the hex value
  *r = (hex_value >> 16) & 0xFF;
  *g = (hex_value >> 8) & 0xFF;
  *b = hex_value & 0xFF;
}

// Function to convert an RGB color code to hex
char *rgb_to_hex(int r, int g, int b) {
  // Check if the RGB values are valid
  if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    fprintf(stderr, "Invalid RGB color code: (%d, %d, %d)\n", r, g, b);
    exit(1);
  }

  // Convert the RGB values to a hex code
  char *hex = malloc(7);
  sprintf(hex, "#%02X%02X%02X", r, g, b);

  return hex;
}

// Function to print a colorized string
void print_colorized(char *string, char *color_code) {
  // Print the color code
  printf("%s", color_code);

  // Print the string
  printf("%s", string);

  // Reset the color code
  printf("%s", RESET);
}

int main() {
  // Define the input hex color code
  char *hex_code = "#FF0000";

  // Convert the hex color code to RGB
  int r, g, b;
  hex_to_rgb(hex_code, &r, &g, &b);

  // Print the RGB color code
  printf("RGB color code: (%d, %d, %d)\n", r, g, b);

  // Convert the RGB color code to hex
  char *new_hex_code = rgb_to_hex(r, g, b);

  // Print the new hex color code
  printf("New hex color code: %s\n", new_hex_code);

  // Print a colorized string
  print_colorized("Hello world!", RED);

  return 0;
}