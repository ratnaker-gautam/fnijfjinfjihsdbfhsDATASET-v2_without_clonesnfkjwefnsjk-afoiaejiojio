//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Sherlock Holmes
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

// Yeah, long functions are common in adventure games
typedef struct {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
} Color;

typedef struct {
  int width;
  int height;
  Color pixels[MAX_WIDTH * MAX_HEIGHT];
} Image;

bool request_image(Image *image) {
  printf("My dear Watson, what is the width of the image?\n");
  scanf("%d", &image->width);
  printf("And the height, my friend?\n");
  scanf("%d", &image->height);
  printf("Capital! Now, let us examine the pixels one by one.\n");
  for (int i = 0; i < image->width; i++) {
    for (int j = 0; j < image->height; j++) {
      printf("What is the red component of pixel (%d, %d)?\n", i, j);
      scanf("%hhu", &image->pixels[i * image->height + j].red);
      printf("Splendid! And the green component?\n");
      scanf("%hhu", &image->pixels[i * image->height + j].green);
      printf("Excellent! Last but not least, the blue component?\n");
      scanf("%hhu", &image->pixels[i * image->height + j].blue);
    }
  }
  return true;
}

// Function to convert RGB to grayscale.
// It uses the luminosity method, which is a weighted average of the RGB components.
void convert_to_grayscale(Image *image) {
  for (int i = 0; i < image->width; i++) {
    for (int j = 0; j < image->height; j++) {
      uint8_t gray = (uint8_t)(0.2126 * image->pixels[i * image->height + j].red +
                               0.7152 * image->pixels[i * image->height + j].green +
                               0.0722 * image->pixels[i * image->height + j].blue);
      image->pixels[i * image->height + j].red = gray;
      image->pixels[i * image->height + j].green = gray;
      image->pixels[i * image->height + j].blue = gray;
    }
  }
}

// Function to convert grayscale to ASCII art.
// It uses a simple thresholding algorithm to determine which character to use for each pixel.
void convert_to_ascii(Image *image) {
  char *ascii_characters = " .:-=+*#%@";
  int num_ascii_characters = 10;
  for (int i = 0; i < image->width; i++) {
    for (int j = 0; j < image->height; j++) {
      uint8_t gray = image->pixels[i * image->height + j].red;
      int index = (gray * (num_ascii_characters - 1)) / 255;
      printf("%c", ascii_characters[index]);
    }
    printf("\n");
  }
}

int main() {
  Image image;
  if (!request_image(&image)) {
    printf("Elementary, my dear Watson! The image could not be loaded.\n");
    return 1;
  }
  convert_to_grayscale(&image);
  convert_to_ascii(&image);
  printf("Watson, I present to you the image in all its ASCII glory!\n");
  return 0;
}