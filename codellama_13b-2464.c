//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: careful
// Color Code Converter Example Program

#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a color
struct Color {
  int red;
  int green;
  int blue;
};

// Function to convert a color from RGB to HEX
struct Color rgb_to_hex(struct Color color) {
  // Convert the RGB values to HEX
  int red_hex = color.red;
  int green_hex = color.green;
  int blue_hex = color.blue;

  // Combine the HEX values into a single hex code
  int hex_code = red_hex << 16 | green_hex << 8 | blue_hex;

  // Return the HEX code as a struct
  struct Color hex_color;
  hex_color.red = red_hex;
  hex_color.green = green_hex;
  hex_color.blue = blue_hex;
  return hex_color;
}

// Function to convert a color from HEX to RGB
struct Color hex_to_rgb(int hex_code) {
  // Extract the RGB values from the HEX code
  int red_hex = hex_code >> 16 & 0xFF;
  int green_hex = hex_code >> 8 & 0xFF;
  int blue_hex = hex_code & 0xFF;

  // Return the RGB values as a struct
  struct Color rgb_color;
  rgb_color.red = red_hex;
  rgb_color.green = green_hex;
  rgb_color.blue = blue_hex;
  return rgb_color;
}

// Function to print a color in RGB format
void print_rgb(struct Color color) {
  printf("RGB: (%d, %d, %d)\n", color.red, color.green, color.blue);
}

// Function to print a color in HEX format
void print_hex(struct Color color) {
  printf("HEX: #%02X%02X%02X\n", color.red, color.green, color.blue);
}

int main() {
  // Define a color in RGB format
  struct Color rgb_color = {255, 0, 0};

  // Convert the color to HEX format
  struct Color hex_color = rgb_to_hex(rgb_color);

  // Print the color in RGB format
  print_rgb(rgb_color);

  // Print the color in HEX format
  print_hex(hex_color);

  // Convert the color back to RGB format
  struct Color rgb_color2 = hex_to_rgb(hex_color.red << 16 | hex_color.green << 8 | hex_color.blue);

  // Print the color in RGB format
  print_rgb(rgb_color2);

  return 0;
}