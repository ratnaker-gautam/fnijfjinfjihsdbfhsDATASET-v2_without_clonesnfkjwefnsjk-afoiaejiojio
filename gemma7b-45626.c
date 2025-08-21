//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE_LENGTH 255

typedef struct ColorCode {
  int red;
  int green;
  int blue;
  int alpha;
} ColorCode;

ColorCode parse_color_code(char *code)
{
  ColorCode color_code;
  char *rgb_ptr, *alpha_ptr;
  int rgb_val, alpha_val;

  rgb_ptr = strchr(code, ',');
  alpha_ptr = strchr(rgb_ptr, ',');

  if (rgb_ptr && alpha_ptr) {
    rgb_val = atoi(rgb_ptr + 1);
    alpha_val = atoi(alpha_ptr + 1);
    color_code.red = rgb_val;
    color_code.green = rgb_val;
    color_code.blue = rgb_val;
    color_code.alpha = alpha_val;
  } else {
    color_code.red = -1;
    color_code.green = -1;
    color_code.blue = -1;
    color_code.alpha = -1;
  }

  return color_code;
}

int main()
{
  char *color_code = "rgb(255, 255, 255), a(255)";
  ColorCode color_code_parsed = parse_color_code(color_code);

  if (color_code_parsed.red != -1 && color_code_parsed.green != -1 &&
      color_code_parsed.blue != -1 && color_code_parsed.alpha != -1) {
    printf("Red: %d, Green: %d, Blue: %d, Alpha: %d\n",
           color_code_parsed.red, color_code_parsed.green,
           color_code_parsed.blue, color_code_parsed.alpha);
  } else {
    printf("Error parsing color code.\n");
  }

  return 0;
}