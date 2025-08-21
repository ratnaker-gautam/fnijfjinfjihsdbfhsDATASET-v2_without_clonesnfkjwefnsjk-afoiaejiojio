//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 255

typedef struct ColorCode {
  int red;
  int green;
  int blue;
  int alpha;
} ColorCode;

ColorCode convert_color_code(char *color_code)
{
  ColorCode color_code_obj;
  char *rgb_ptr, *a_ptr;
  int i = 0;

  rgb_ptr = strchr(color_code, ',');
  a_ptr = strchr(rgb_ptr, ',');

  if (rgb_ptr && a_ptr)
  {
    color_code_obj.red = atoi(rgb_ptr + 1);
    color_code_obj.green = atoi(a_ptr + 1);
    color_code_obj.blue = atoi(color_code);
    color_code_obj.alpha = MAX_COLOR_CODE - atoi(a_ptr + 1);
  }
  else
  {
    printf("Invalid color code.\n");
    exit(1);
  }

  return color_code_obj;
}

int main()
{
  char *color_code = "RGB(255, 0, 0), A(25)";
  ColorCode color_code_obj = convert_color_code(color_code);

  printf("Red: %d\n", color_code_obj.red);
  printf("Green: %d\n", color_code_obj.green);
  printf("Blue: %d\n", color_code_obj.blue);
  printf("Alpha: %d\n", color_code_obj.alpha);

  return 0;
}