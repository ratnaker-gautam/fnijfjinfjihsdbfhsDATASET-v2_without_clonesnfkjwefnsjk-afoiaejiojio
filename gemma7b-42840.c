//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

void convert_color(int r, int g, int b) {
  int hue, sat, val;
  float c_temp;

  // Calculate hue
  hue = (int) (120 * atan2(g - r, 2 * r - 2 * g) / 3.14159) + 120;

  // Calculate saturation
  sat = (int) (255 - 2 * (r + g + b) / 255) * 2;

  // Calculate value
  val = (int) (255 - (r + g + b) / 255) * 2;

  // Convert hue to color name
  c_temp = hue / 60.0;
  switch ( (int) c_temp ) {
    case 0:
      printf("Red\n");
      break;
    case 1:
      printf("Orange\n");
      break;
    case 2:
      printf("Yellow\n");
      break;
    case 3:
      printf("Green\n");
      break;
    case 4:
      printf("Blue\n");
      break;
    case 5:
      printf("Purple\n");
      break;
  }

  // Print saturation and value
  printf("Saturation: %d%\n", sat);
  printf("Value: %d%\n", val);
}

int main() {
  int r, g, b;

  printf("Enter the red value: ");
  scanf("%d", &r);

  printf("Enter the green value: ");
  scanf("%d", &g);

  printf("Enter the blue value: ");
  scanf("%d", &b);

  convert_color(r, g, b);

  return 0;
}