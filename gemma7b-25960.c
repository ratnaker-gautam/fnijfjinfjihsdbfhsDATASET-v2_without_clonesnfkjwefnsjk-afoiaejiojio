//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 10

typedef struct Color {
  int r;
  int g;
  int b;
  int a;
} Color;

Color convert_color(char *color_code) {
  Color color;

  // Parse the color code into RGB and A values
  switch (color_code[0]) {
    case 'r':
      color.r = atoi(&color_code[2]);
      break;
    case 'g':
      color.g = atoi(&color_code[2]);
      break;
    case 'b':
      color.b = atoi(&color_code[2]);
      break;
    case 'a':
      color.a = atoi(&color_code[2]);
      break;
  }

  // Validate the values
  if (color.r < 0 || color.r > 255) {
    color.r = -1;
  }
  if (color.g < 0 || color.g > 255) {
    color.g = -1;
  }
  if (color.b < 0 || color.b > 255) {
    color.b = -1;
  }
  if (color.a < 0 || color.a > 255) {
    color.a = -1;
  }

  return color;
}

int main() {
  char *color_code = "rgb(255, 255, 255)";
  Color color = convert_color(color_code);

  if (color.r != -1 && color.g != -1 && color.b != -1) {
    printf("RGB: (%d, %d, %d)\n", color.r, color.g, color.b);
  } else {
    printf("Error converting color code.\n");
  }

  return 0;
}