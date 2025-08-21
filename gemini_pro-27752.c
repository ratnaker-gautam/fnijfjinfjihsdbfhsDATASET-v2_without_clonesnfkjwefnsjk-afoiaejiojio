//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define IMAGE_SIZE (IMAGE_WIDTH * IMAGE_HEIGHT)

typedef unsigned char byte;

byte image[IMAGE_SIZE];

void read_image(const char *filename) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    fprintf(stderr, "Error opening file %s\n", filename);
    exit(EXIT_FAILURE);
  }
  fread(image, sizeof(byte), IMAGE_SIZE, file);
  fclose(file);
}

void write_image(const char *filename) {
  FILE *file = fopen(filename, "wb");
  if (file == NULL) {
    fprintf(stderr, "Error opening file %s\n", filename);
    exit(EXIT_FAILURE);
  }
  fwrite(image, sizeof(byte), IMAGE_SIZE, file);
  fclose(file);
}

void flip_image() {
  for (int i = 0; i < IMAGE_WIDTH / 2; i++) {
    for (int j = 0; j < IMAGE_HEIGHT; j++) {
      byte temp = image[i + j * IMAGE_WIDTH];
      image[i + j * IMAGE_WIDTH] = image[IMAGE_WIDTH - i - 1 + j * IMAGE_WIDTH];
      image[IMAGE_WIDTH - i - 1 + j * IMAGE_WIDTH] = temp;
    }
  }
}

void change_brightness(int delta) {
  for (int i = 0; i < IMAGE_SIZE; i++) {
    int new_value = image[i] + delta;
    if (new_value < 0) new_value = 0;
    if (new_value > 255) new_value = 255;
    image[i] = new_value;
  }
}

void change_contrast(float factor) {
  float midpoint = 128.0f;
  for (int i = 0; i < IMAGE_SIZE; i++) {
    float new_value = (image[i] - midpoint) * factor + midpoint;
    if (new_value < 0) new_value = 0;
    if (new_value > 255) new_value = 255;
    image[i] = new_value;
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  read_image(argv[1]);

  flip_image();
  change_brightness(100);
  change_contrast(1.5f);

  write_image("output.bmp");

  return EXIT_SUCCESS;
}