//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 10

typedef struct Color {
  int r;
  int g;
  int b;
} Color;

Color convert_color(char *color_str)
{
  Color color;
  char *end;
  int value;

  color.r = color.g = color.b = 0;

  switch (color_str[0]) {
    case 'R':
      color.r = strtol(color_str + 1, &end, 10);
      if (*end != ',') {
        return color;
      }
      break;
    case 'G':
      color.g = strtol(color_str + 1, &end, 10);
      if (*end != ',') {
        return color;
      }
      break;
    case 'B':
      color.b = strtol(color_str + 1, &end, 10);
      if (*end != ')') {
        return color;
      }
      break;
  }

  return color;
}

int main()
{
  Color color = convert_color("red, green, blue");

  printf("Red: %d, Green: %d, Blue: %d\n", color.r, color.g, color.b);

  return 0;
}