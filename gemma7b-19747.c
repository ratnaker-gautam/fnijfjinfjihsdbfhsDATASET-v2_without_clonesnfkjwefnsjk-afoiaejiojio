//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGE_SIZE 1024 * 1024

typedef struct Image {
  int width;
  int height;
  unsigned char *pixels;
} Image;

Image *image_load(char *filename) {
  Image *image = malloc(sizeof(Image));

  image->width = 1024;
  image->height = 1024;
  image->pixels = malloc(MAX_IMAGE_SIZE);

  FILE *file = fopen(filename, "rb");
  if (file) {
    fread(image->pixels, MAX_IMAGE_SIZE, 1, file);
    fclose(file);
  } else {
    free(image);
    return NULL;
  }

  return image;
}

void image_save(Image *image, char *filename) {
  FILE *file = fopen(filename, "wb");
  if (file) {
    fwrite(image->pixels, MAX_IMAGE_SIZE, 1, file);
    fclose(file);
  } else {
    free(image);
    return NULL;
  }
}

int main() {
  Image *image = image_load("image.jpg");
  image_save(image, "image_edited.jpg");

  free(image);

  return 0;
}