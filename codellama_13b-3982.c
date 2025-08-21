//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: single-threaded
// C Color Code Converter Example Program
#include <stdio.h>

// Define a structure to represent a color
typedef struct {
  int red;
  int green;
  int blue;
} Color;

// Define a function to convert a color code to a Color structure
Color convertColorCode(int colorCode) {
  Color color;
  color.red = (colorCode >> 16) & 0xFF;
  color.green = (colorCode >> 8) & 0xFF;
  color.blue = colorCode & 0xFF;
  return color;
}

// Define a function to print a Color structure
void printColor(Color color) {
  printf("Color (%d, %d, %d)\n", color.red, color.green, color.blue);
}

// Define a function to convert a Color structure to a color code
int convertColor(Color color) {
  return (color.red << 16) | (color.green << 8) | color.blue;
}

// Define a function to test the color code converter
void testColorCodeConverter() {
  Color color;
  int colorCode;

  // Test 1: Convert a color code to a Color structure
  colorCode = 0xFF0000; // Red
  color = convertColorCode(colorCode);
  printColor(color);

  // Test 2: Convert a Color structure to a color code
  color.red = 0xFF;
  color.green = 0x00;
  color.blue = 0x00;
  colorCode = convertColor(color);
  printf("Color code: %d\n", colorCode);

  // Test 3: Convert a color code to a Color structure and then back to a color code
  colorCode = 0x00FF00; // Green
  color = convertColorCode(colorCode);
  colorCode = convertColor(color);
  printf("Color code: %d\n", colorCode);
}

// Main function
int main() {
  testColorCodeConverter();
  return 0;
}