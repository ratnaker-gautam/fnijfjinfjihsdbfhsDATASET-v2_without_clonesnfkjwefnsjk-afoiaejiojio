//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Let's create a function that converts a hex color code to RGB.
  // We'll call it "hexToRGB" because that's what it does.
  unsigned int hexToRGB(char *hex) {
    // First, we need to check if the hex code is valid.
    // It should be a 6-character string, starting with a '#' character.
    if (strlen(hex) != 6 || hex[0] != '#') {
      printf("Invalid hex color code: %s\n", hex);
      return 0;
    }

    // Now, let's convert the hex code to an RGB value.
    // We'll do this by converting each pair of hex characters to an integer.
    unsigned int r = (hex[1] - '0') * 16 + (hex[2] - '0');
    unsigned int g = (hex[3] - '0') * 16 + (hex[4] - '0');
    unsigned int b = (hex[5] - '0') * 16 + (hex[6] - '0');

    // Finally, let's return the RGB value as a single unsigned int.
    return (r << 16) | (g << 8) | b;
  }

  // Now, let's create a function that converts an RGB value to a hex color code.
  // We'll call it "rgbToHex" because that's what it does.
  char *rgbToHex(unsigned int rgb) {
    // First, we need to check if the RGB value is valid.
    // It should be a 32-bit integer, with the red, green, and blue values stored in the upper 8 bits of each byte.
    if (rgb > 0xFFFFFFFF) {
      printf("Invalid RGB value: %u\n", rgb);
      return NULL;
    }

    // Now, let's convert the RGB value to a hex color code.
    // We'll do this by converting each byte of the RGB value to a pair of hex characters.
    char *hex = malloc(7);
    sprintf(hex, "#%02X%02X%02X", (rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);

    // Finally, let's return the hex color code as a string.
    return hex;
  }

  // Now, let's test our functions by converting some hex color codes to RGB values and back.
  char *hexCodes[] = {"#FF0000", "#00FF00", "#0000FF", "#FFFFFF", "#000000"};
  for (int i = 0; i < 5; i++) {
    unsigned int rgb = hexToRGB(hexCodes[i]);
    char *hex = rgbToHex(rgb);
    printf("%s -> %u -> %s\n", hexCodes[i], rgb, hex);
    free(hex);
  }

  return 0;
}