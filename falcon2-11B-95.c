//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Get the color name from user
  char colorName[50];
  printf("Enter a color name: ");
  fgets(colorName, sizeof(colorName), stdin);

  // Convert the color name to RGB values
  int red, green, blue;
  if(strcmp(colorName, "white") == 0) {
    red = 255;
    green = 255;
    blue = 255;
  } else if(strcmp(colorName, "black") == 0) {
    red = 0;
    green = 0;
    blue = 0;
  } else if(strcmp(colorName, "red") == 0) {
    red = 255;
    green = 0;
    blue = 0;
  } else if(strcmp(colorName, "green") == 0) {
    red = 0;
    green = 255;
    blue = 0;
  } else if(strcmp(colorName, "blue") == 0) {
    red = 0;
    green = 0;
    blue = 255;
  } else if(strcmp(colorName, "yellow") == 0) {
    red = 255;
    green = 255;
    blue = 0;
  } else if(strcmp(colorName, "orange") == 0) {
    red = 255;
    green = 128;
    blue = 0;
  } else if(strcmp(colorName, "purple") == 0) {
    red = 128;
    green = 0;
    blue = 128;
  } else if(strcmp(colorName, "brown") == 0) {
    red = 165;
    green = 42;
    blue = 42;
  } else {
    printf("Invalid color name!\n");
    return 1;
  }

  // Print the RGB values
  printf("RGB values for %s are: (%d, %d, %d)\n", colorName, red, green, blue);

  return 0;
}