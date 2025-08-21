//Code Llama-13B DATASET v1.0 Category: Image to ASCII art converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEIGHT 25
#define MAX_WIDTH 80

void print_image_ascii(const char *image_file) {
  FILE *image = fopen(image_file, "rb");
  if (!image) {
    printf("Error: unable to open image file.\n");
    return;
  }

  unsigned char *image_data = malloc(MAX_HEIGHT * MAX_WIDTH);
  if (!image_data) {
    printf("Error: unable to allocate memory for image data.\n");
    fclose(image);
    return;
  }

  fread(image_data, 1, MAX_HEIGHT * MAX_WIDTH, image);
  fclose(image);

  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      unsigned char pixel = image_data[y * MAX_WIDTH + x];
      unsigned char r = pixel & 0xFF;
      unsigned char g = (pixel >> 8) & 0xFF;
      unsigned char b = (pixel >> 16) & 0xFF;
      unsigned char luma = (r * 0.299 + g * 0.587 + b * 0.114) / 255;
      char ascii_char = (luma > 0.5) ? '#' : ' ';
      printf("%c", ascii_char);
    }
    printf("\n");
  }

  free(image_data);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s image_file\n", argv[0]);
    return 1;
  }

  print_image_ascii(argv[1]);

  return 0;
}