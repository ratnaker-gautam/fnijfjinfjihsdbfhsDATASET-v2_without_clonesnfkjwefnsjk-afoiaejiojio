//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Color {
  int red;
  int green;
  int blue;
  int alpha;
};

struct Color convert_color(char *color_code) {
  struct Color color;
  char *rgb_str, *alpha_str;
  int rgb_values[3], alpha_value;

  // Extract RGB values from the color code
  rgb_str = strchr(color_code, '(');
  rgb_str += 1;
  alpha_str = strchr(rgb_str, ')');
  rgb_values[0] = atoi(rgb_str);
  rgb_values[1] = atoi(rgb_str + 1);
  rgb_values[2] = atoi(rgb_str + 2);

  // Extract alpha value (optional)
  if (alpha_str) {
    alpha_str += 1;
    alpha_value = atoi(alpha_str);
    color.alpha = alpha_value;
  } else {
    color.alpha = 255;
  }

  // Initialize the color structure
  color.red = rgb_values[0];
  color.green = rgb_values[1];
  color.blue = rgb_values[2];

  return color;
}

int main() {
  char *color_code = "rgb(255, 255, 255)";
  struct Color color = convert_color(color_code);

  printf("Red: %d\n", color.red);
  printf("Green: %d\n", color.green);
  printf("Blue: %d\n", color.blue);
  printf("Alpha: %d\n", color.alpha);

  return 0;
}