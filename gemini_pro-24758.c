//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the RGB color structure
typedef struct {
  unsigned char red;
  unsigned char green;
  unsigned char blue;
} RGB;

// Define the HSV color structure
typedef struct {
  float hue;
  float saturation;
  float value;
} HSV;

// Convert RGB to HSV
void rgb_to_hsv(RGB rgb, HSV *hsv) {
  float r = rgb.red / 255.0f;
  float g = rgb.green / 255.0f;
  float b = rgb.blue / 255.0f;

  float max = fmax(r, fmax(g, b));
  float min = fmin(r, fmin(g, b));
  float delta = max - min;

  hsv->value = max;

  if (delta == 0) {
    hsv->hue = 0;
    hsv->saturation = 0;
  } else {
    hsv->hue = fmod(
        (60 * ((r - g) / delta + (g - b) / delta) + 360),
        360);
    hsv->saturation = delta / max;
  }
}

// Convert HSV to RGB
void hsv_to_rgb(HSV hsv, RGB *rgb) {
  float h = hsv.hue;
  float s = hsv.saturation;
  float v = hsv.value;

  float c = v * s;
  float x = c * (1 - fabs(fmod(h / 60.0f, 2) - 1));
  float m = v - c;

  if (h >= 0 && h < 60) {
    rgb->red = (c + m) * 255;
    rgb->green = (x + m) * 255;
    rgb->blue = m * 255;
  } else if (h >= 60 && h < 120) {
    rgb->red = (x + m) * 255;
    rgb->green = (c + m) * 255;
    rgb->blue = m * 255;
  } else if (h >= 120 && h < 180) {
    rgb->red = m * 255;
    rgb->green = (c + m) * 255;
    rgb->blue = (x + m) * 255;
  } else if (h >= 180 && h < 240) {
    rgb->red = m * 255;
    rgb->green = (x + m) * 255;
    rgb->blue = (c + m) * 255;
  } else if (h >= 240 && h < 300) {
    rgb->red = (x + m) * 255;
    rgb->green = m * 255;
    rgb->blue = (c + m) * 255;
  } else if (h >= 300 && h < 360) {
    rgb->red = (c + m) * 255;
    rgb->green = m * 255;
    rgb->blue = (x + m) * 255;
  }
}

// Print the RGB color
void print_rgb(RGB rgb) {
  printf("RGB: (%d, %d, %d)\n", rgb.red, rgb.green, rgb.blue);
}

// Print the HSV color
void print_hsv(HSV hsv) {
  printf("HSV: (%.2f, %.2f, %.2f)\n", hsv.hue, hsv.saturation, hsv.value);
}

// Main function
int main() {
  // Define the RGB color
  RGB rgb = {255, 0, 0};

  // Convert RGB to HSV
  HSV hsv;
  rgb_to_hsv(rgb, &hsv);

  // Print the RGB and HSV colors
  print_rgb(rgb);
  print_hsv(hsv);

  // Convert HSV to RGB
  RGB rgb2;
  hsv_to_rgb(hsv, &rgb2);

  // Print the RGB color
  print_rgb(rgb2);

  return 0;
}