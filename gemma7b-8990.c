//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 80

int main() {
  char image[MAX_WIDTH * MAX_WIDTH];
  int width, height;

  printf("Enter the width of the image: ");
  scanf("%d", &width);

  printf("Enter the height of the image: ");
  scanf("%d", &height);

  printf("Enter the image data (each pixel as a number, separated by spaces): ");
  scanf("%s", image);

  convert_image_to_ascii(image, width, height);

  return 0;
}

void convert_image_to_ascii(char *image, int width, int height) {
  int i, j, k;

  for (i = 0; i < height; i++) {
    for (j = 0; j < width; j++) {
      int pixel = image[i * width + j];

      switch (pixel) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf(". ");
          break;
        case 2:
          printf("o ");
          break;
        case 3:
          printf("* ");
          break;
        default:
          printf("Error: invalid pixel value.");
          break;
      }
    }

    printf("\n");
  }
}