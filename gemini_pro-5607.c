//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  uint8_t *data;
  size_t width, height, channels;
} image_t;

image_t *load_image(const char *filename) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    fprintf(stderr, "Error opening file %s\n", filename);
    return NULL;
  }
  image_t *image = malloc(sizeof(image_t));
  if (!image) {
    fprintf(stderr, "Error allocating memory for image\n");
    fclose(file);
    return NULL;
  }
  uint8_t header[54];
  if (fread(header, 1, 54, file) != 54) {
    fprintf(stderr, "Error reading header from file\n");
    fclose(file);
    free(image);
    return NULL;
  }
  image->width = *(uint32_t *)&header[18];
  image->height = *(uint32_t *)&header[22];
  image->channels = 3;
  image->data = malloc(image->width * image->height * image->channels);
  if (!image->data) {
    fprintf(stderr, "Error allocating memory for image data\n");
    fclose(file);
    free(image);
    return NULL;
  }
  if (fread(image->data, 1, image->width * image->height * image->channels, file) != image->width * image->height * image->channels) {
    fprintf(stderr, "Error reading image data from file\n");
    fclose(file);
    free(image->data);
    free(image);
    return NULL;
  }
  fclose(file);
  return image;
}

void save_image(const char *filename, image_t *image) {
  FILE *file = fopen(filename, "wb");
  if (!file) {
    fprintf(stderr, "Error opening file %s\n", filename);
    return;
  }
  uint8_t header[54];
  header[0] = 'B';
  header[1] = 'M';
  *(uint32_t *)&header[2] = 54 + image->width * image->height * image->channels;
  *(uint32_t *)&header[10] = 54;
  *(uint32_t *)&header[14] = 40;
  *(uint32_t *)&header[18] = image->width;
  *(uint32_t *)&header[22] = image->height;
  *(uint16_t *)&header[26] = 1;
  *(uint16_t *)&header[28] = image->channels * 8;
  *(uint32_t *)&header[34] = 0;
  *(uint32_t *)&header[38] = 0;
  *(uint32_t *)&header[42] = 0;
  *(uint32_t *)&header[46] = 0;
  if (fwrite(header, 1, 54, file) != 54) {
    fprintf(stderr, "Error writing header to file\n");
    fclose(file);
    return;
  }
  if (fwrite(image->data, 1, image->width * image->height * image->channels, file) != image->width * image->height * image->channels) {
    fprintf(stderr, "Error writing image data to file\n");
    fclose(file);
    return;
  }
  fclose(file);
}

void flip_image(image_t *image) {
  for (size_t y = 0; y < image->height / 2; y++) {
    for (size_t x = 0; x < image->width; x++) {
      for (size_t c = 0; c < image->channels; c++) {
        uint8_t temp = image->data[y * image->width * image->channels + x * image->channels + c];
        image->data[y * image->width * image->channels + x * image->channels + c] = image->data[(image->height - y - 1) * image->width * image->channels + x * image->channels + c];
        image->data[(image->height - y - 1) * image->width * image->channels + x * image->channels + c] = temp;
      }
    }
  }
}

void change_brightness(image_t *image, int brightness) {
  for (size_t i = 0; i < image->width * image->height * image->channels; i++) {
    image->data[i] += brightness;
    if (image->data[i] > 255) {
      image->data[i] = 255;
    } else if (image->data[i] < 0) {
      image->data[i] = 0;
    }
  }
}

void change_contrast(image_t *image, float contrast) {
  for (size_t i = 0; i < image->width * image->height * image->channels; i++) {
    image->data[i] = (image->data[i] - 128) * contrast + 128;
    if (image->data[i] > 255) {
      image->data[i] = 255;
    } else if (image->data[i] < 0) {
      image->data[i] = 0;
    }
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }
  image_t *image = load_image(argv[1]);
  if (!image) {
    return 1;
  }
  flip_image(image);
  change_brightness(image, 50);
  change_contrast(image, 1.5);
  save_image("output.bmp", image);
  free(image->data);
  free(image);
  return 0;
}