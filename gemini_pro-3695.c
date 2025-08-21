//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A rainbow of colors for your viewing pleasure!
char *colors[] = {"red", "orange", "yellow", "green", "blue", "indigo", "violet"};

// A function to convert a color name to its RGB value.
int color_to_rgb(char *color) {
  int r, g, b;

  if (strcmp(color, "red") == 0) {
    r = 255;
    g = 0;
    b = 0;
  } else if (strcmp(color, "orange") == 0) {
    r = 255;
    g = 128;
    b = 0;
  } else if (strcmp(color, "yellow") == 0) {
    r = 255;
    g = 255;
    b = 0;
  } else if (strcmp(color, "green") == 0) {
    r = 0;
    g = 255;
    b = 0;
  } else if (strcmp(color, "blue") == 0) {
    r = 0;
    g = 0;
    b = 255;
  } else if (strcmp(color, "indigo") == 0) {
    r = 75;
    g = 0;
    b = 130;
  } else if (strcmp(color, "violet") == 0) {
    r = 148;
    g = 0;
    b = 211;
  } else {
    // Default to black if the color is not recognized.
    r = 0;
    g = 0;
    b = 0;
  }

  // Return the RGB value as a 24-bit integer.
  return (r << 16) | (g << 8) | b;
}

// A function to convert an RGB value to a color name.
char *rgb_to_color(int rgb) {
  int r, g, b;

  // Extract the RGB values from the 24-bit integer.
  r = (rgb >> 16) & 0xFF;
  g = (rgb >> 8) & 0xFF;
  b = rgb & 0xFF;

  // Compare the RGB values to the colors in our rainbow.
  if (r == 255 && g == 0 && b == 0) {
    return "red";
  } else if (r == 255 && g == 128 && b == 0) {
    return "orange";
  } else if (r == 255 && g == 255 && b == 0) {
    return "yellow";
  } else if (r == 0 && g == 255 && b == 0) {
    return "green";
  } else if (r == 0 && g == 0 && b == 255) {
    return "blue";
  } else if (r == 75 && g == 0 && b == 130) {
    return "indigo";
  } else if (r == 148 && g == 0 && b == 211) {
    return "violet";
  } else {
    // Default to black if the RGB value is not recognized.
    return "black";
  }
}

// A function to print a color swatch.
void print_color_swatch(char *color, int rgb) {
  printf("%s: %06X  ", color, rgb);

  // Print a block of color 10 characters wide.
  for (int i = 0; i < 10; i++) {
    printf("%c", 219);
  }

  printf("\n");
}

int main() {
  // Print a header for the color swatches.
  printf("Here is a rainbow of colors!\n\n");

  // Loop through the colors in our rainbow and print a swatch for each one.
  for (int i = 0; i < 7; i++) {
    int rgb = color_to_rgb(colors[i]);
    print_color_swatch(colors[i], rgb);
  }

  // Print a footer for the color swatches.
  printf("\nEnjoy the colors!");

  return 0;
}