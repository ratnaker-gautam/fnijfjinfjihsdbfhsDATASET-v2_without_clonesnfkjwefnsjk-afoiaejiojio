//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: active
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  unsigned char r, g, b;
} pixel;

int main(int argc, char *argv[]) {
  // Check for correct usage
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <input file> <output file> <operation>\n", argv[0]);
    return 1;
  }

  // Read the input image
  FILE *input = fopen(argv[1], "rb");
  if (input == NULL) {
    fprintf(stderr, "Error opening input file: %s\n", argv[1]);
    return 1;
  }

  // Get the image dimensions
  int width, height;
  fscanf(input, "%d %d\n", &width, &height);

  // Read the image data
  pixel *data = malloc(width * height * sizeof(pixel));
  fread(data, sizeof(pixel), width * height, input);
  fclose(input);

  // Perform the operation
  int operation = atoi(argv[3]);
  switch (operation) {
    case 1:
      // Flip the image horizontally
      for (int i = 0; i < height; i++) {
        for (int j = 0; j < width / 2; j++) {
          pixel temp = data[i * width + j];
          data[i * width + j] = data[i * width + width - j - 1];
          data[i * width + width - j - 1] = temp;
        }
      }
      break;
    case 2:
      // Flip the image vertically
      for (int i = 0; i < height / 2; i++) {
        for (int j = 0; j < width; j++) {
          pixel temp = data[i * width + j];
          data[i * width + j] = data[(height - i - 1) * width + j];
          data[(height - i - 1) * width + j] = temp;
        }
      }
      break;
    case 3:
      // Change the brightness
      int brightness = atoi(argv[4]);
      for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
          data[i * width + j].r = (data[i * width + j].r + brightness) % 256;
          data[i * width + j].g = (data[i * width + j].g + brightness) % 256;
          data[i * width + j].b = (data[i * width + j].b + brightness) % 256;
        }
      }
      break;
    case 4:
      // Change the contrast
      int contrast = atoi(argv[4]);
      for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
          data[i * width + j].r = (data[i * width + j].r * contrast) / 100;
          data[i * width + j].g = (data[i * width + j].g * contrast) / 100;
          data[i * width + j].b = (data[i * width + j].b * contrast) / 100;
        }
      }
      break;
  }

  // Write the output image
  FILE *output = fopen(argv[2], "wb");
  if (output == NULL) {
    fprintf(stderr, "Error opening output file: %s\n", argv[2]);
    return 1;
  }

  fprintf(output, "%d %d\n", width, height);
  fwrite(data, sizeof(pixel), width * height, output);
  fclose(output);

  // Free the data
  free(data);

  return 0;
}