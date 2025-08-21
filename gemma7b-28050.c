//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_IMAGE_SIZE 1024

typedef struct Image {
  int width;
  int height;
  int **pixels;
} Image;

Image *image_create(int w, int h) {
  Image *img = malloc(sizeof(Image));
  img->width = w;
  img->height = h;
  img->pixels = malloc(h * sizeof(int *) + w * sizeof(int));
  for (int i = 0; i < h; i++) {
    img->pixels[i] = malloc(w * sizeof(int));
  }
  return img;
}

void image_destroy(Image *img) {
  for (int i = 0; i < img->height; i++) {
    free(img->pixels[i]);
  }
  free(img->pixels);
  free(img);
}

int main() {
  Image *img = image_create(8, 8);
  img->pixels[0][0] = 1;
  img->pixels[0][1] = 1;
  img->pixels[0][2] = 1;
  img->pixels[1][1] = 1;
  img->pixels[1][2] = 1;
  img->pixels[2][2] = 1;
  img->pixels[2][3] = 1;

  ascii_image(img);

  image_destroy(img);

  return 0;
}

void ascii_image(Image *img) {
  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      int pixel_value = img->pixels[y][x];
      switch (pixel_value) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf("#");
          break;
        default:
          printf("!");
          break;
      }
    }
    printf("\n");
  }
}