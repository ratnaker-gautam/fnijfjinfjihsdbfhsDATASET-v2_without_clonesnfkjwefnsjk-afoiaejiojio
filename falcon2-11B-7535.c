//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_HIDDEN 10

typedef struct {
  int width;
  int height;
  int size;
  unsigned char *image;
  unsigned char *hidden;
} Image;

void createImage(Image *image, int width, int height) {
  image->width = width;
  image->height = height;
  image->size = width * height;
  image->image = malloc(image->size);
  image->hidden = malloc(MAX_HIDDEN);
}

void createHidden(Image *image, unsigned char *hidden) {
  int i;
  for (i = 0; i < MAX_HIDDEN; i++) {
    hidden[i] = i;
  }
}

void hideInImage(Image *image, unsigned char *hidden) {
  int i, j, k, l;
  for (i = 0; i < MAX_HIDDEN; i++) {
    for (j = 0; j < image->width; j++) {
      for (k = 0; k < image->height; k++) {
        for (l = 0; l < MAX_SIZE; l++) {
          image->image[l * 3 + j * image->width + k] = hidden[i];
        }
      }
    }
  }
}

void showHidden(Image *image, unsigned char *hidden) {
  int i, j, k, l;
  for (i = 0; i < MAX_HIDDEN; i++) {
    printf("%d: ", i);
    for (j = 0; j < image->width; j++) {
      for (k = 0; k < image->height; k++) {
        for (l = 0; l < MAX_SIZE; l++) {
          printf("%d ", hidden[i]);
        }
      }
      printf("\n");
    }
    printf("\n");
  }
}

int main() {
  Image image;
  unsigned char hidden[MAX_HIDDEN];
  createImage(&image, 10, 10);
  createHidden(&image, hidden);
  hideInImage(&image, hidden);
  showHidden(&image, hidden);
  return 0;
}