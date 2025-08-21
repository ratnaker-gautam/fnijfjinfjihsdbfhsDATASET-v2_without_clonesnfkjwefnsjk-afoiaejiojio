//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: scientific
#include <stdio.h>

// Define a structure to represent a color
struct color {
  int r;
  int g;
  int b;
};

// Define a function to convert a color from RGB to HSV
struct color rgb_to_hsv(struct color rgb) {
  float r = rgb.r / 255.0;
  float g = rgb.g / 255.0;
  float b = rgb.b / 255.0;

  float max = fmaxf(r, fmaxf(g, b));
  float min = fminf(r, fminf(g, b));
  float h = 0.0;
  float s = 0.0;
  float v = max;

  if (max != 0) {
    s = (max - min) / max;
  }

  if (max == min) {
    h = 0.0;
  } else if (max == r) {
    h = 60 * (g - b) / (max - min);
  } else if (max == g) {
    h = 60 * (b - r) / (max - min) + 120;
  } else if (max == b) {
    h = 60 * (r - g) / (max - min) + 240;
  }

  return (struct color){ h, s, v };
}

// Define a function to convert a color from HSV to RGB
struct color hsv_to_rgb(struct color hsv) {
  float h = hsv.r;
  float s = hsv.g;
  float v = hsv.b;

  float c = v * s;
  float x = c * (1 - fabs(fmod(h / 60.0, 2) - 1));
  float m = v - c;

  float r, g, b;
  if (h < 60) {
    r = c;
    g = x;
    b = 0;
  } else if (h < 120) {
    r = x;
    g = c;
    b = 0;
  } else if (h < 180) {
    r = 0;
    g = c;
    b = x;
  } else if (h < 240) {
    r = 0;
    g = x;
    b = c;
  } else if (h < 300) {
    r = x;
    g = 0;
    b = c;
  } else {
    r = c;
    g = 0;
    b = x;
  }

  return (struct color){ r + m, g + m, b + m };
}

int main() {
  // Define an RGB color
  struct color rgb = { 100, 150, 200 };

  // Convert the RGB color to HSV
  struct color hsv = rgb_to_hsv(rgb);

  // Print the HSV color
  printf("HSV color: (%d, %d, %d)\n", hsv.r, hsv.g, hsv.b);

  // Convert the HSV color back to RGB
  struct color rgb2 = hsv_to_rgb(hsv);

  // Print the converted RGB color
  printf("Converted RGB color: (%d, %d, %d)\n", rgb2.r, rgb2.g, rgb2.b);

  return 0;
}