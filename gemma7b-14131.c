//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 256

int main() {
  char color_code[MAX_COLOR_CODE];
  int red, green, blue, alpha;

  // Get the color code from the user
  printf("Enter the color code: ");
  scanf("%s", color_code);

  // Validate the color code
  if (validate_color_code(color_code)) {
    // Convert the color code to RGB and alpha values
    convert_color_code(color_code, &red, &green, &blue, &alpha);

    // Print the RGB and alpha values
    printf("Red: %d\n", red);
    printf("Green: %d\n", green);
    printf("Blue: %d\n", blue);
    printf("Alpha: %d\n", alpha);
  } else {
    printf("Invalid color code.\n");
  }

  return 0;
}

int validate_color_code(char *color_code) {
  // Check if the color code is too long
  if (strlen(color_code) > MAX_COLOR_CODE) {
    return 0;
  }

  // Check if the color code contains invalid characters
  for (int i = 0; i < strlen(color_code); i++) {
    if (!isalnum(color_code[i])) {
      return 0;
    }
  }

  // Check if the color code is in the correct format
  if (color_code[0] != '#' || color_code[1] != '{' || color_code[2] != '}') {
    return 0;
  }

  return 1;
}

void convert_color_code(char *color_code, int *red, int *green, int *blue, int *alpha) {
  // Extract the RGB and alpha values from the color code
  *red = atoi(&color_code[3]);
  *green = atoi(&color_code[5]);
  *blue = atoi(&color_code[7]);
  *alpha = atoi(&color_code[9]);
}