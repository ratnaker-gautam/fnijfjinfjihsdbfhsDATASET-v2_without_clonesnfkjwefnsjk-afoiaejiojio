//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
  unsigned char *data;
  int width;
  int height;
  int channels;
} Image;

Image *read_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("Error opening file");
    return NULL;
  }

  // Read header
  unsigned char header[18];
  if (fread(header, 1, 18, fp) != 18) {
    perror("Error reading header");
    fclose(fp);
    return NULL;
  }

  // Check if it's a BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: Not a BMP file\n");
    fclose(fp);
    return NULL;
  }

  // Get image dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Get number of channels
  int channels = *(int *)&header[28];

  // Allocate memory for image data
  Image *image = malloc(sizeof(Image));
  image->data = malloc(width * height * channels);
  image->width = width;
  image->height = height;
  image->channels = channels;

  // Read image data
  if (fread(image->data, 1, width * height * channels, fp) != width * height * channels) {
    perror("Error reading image data");
    fclose(fp);
    free(image->data);
    free(image);
    return NULL;
  }

  fclose(fp);

  return image;
}

void write_image(const Image *image, const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    perror("Error opening file");
    return;
  }

  // Write header
  unsigned char header[18] = {
    'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 0, 0, 0, 0
  };
  *(int *)&header[18] = image->width;
  *(int *)&header[22] = image->height;
  *(int *)&header[28] = image->channels;
  if (fwrite(header, 1, 18, fp) != 18) {
    perror("Error writing header");
    fclose(fp);
    return;
  }

  // Write image data
  if (fwrite(image->data, 1, image->width * image->height * image->channels, fp) != image->width * image->height * image->channels) {
    perror("Error writing image data");
    fclose(fp);
    return;
  }

  fclose(fp);
}

void flip_image(Image *image) {
  int width = image->width;
  int height = image->height;
  int channels = image->channels;
  for (int i = 0; i < height / 2; i++) {
    for (int j = 0; j < width; j++) {
      for (int k = 0; k < channels; k++) {
        unsigned char temp = image->data[i * width * channels + j * channels + k];
        image->data[i * width * channels + j * channels + k] = image->data[(height - i - 1) * width * channels + j * channels + k];
        image->data[(height - i - 1) * width * channels + j * channels + k] = temp;
      }
    }
  }
}

void change_brightness(Image *image, float brightness) {
  int width = image->width;
  int height = image->height;
  int channels = image->channels;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      for (int k = 0; k < channels; k++) {
        image->data[i * width * channels + j * channels + k] = (unsigned char)(image->data[i * width * channels + j * channels + k] * brightness);
      }
    }
  }
}

void change_contrast(Image *image, float contrast) {
  int width = image->width;
  int height = image->height;
  int channels = image->channels;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      for (int k = 0; k < channels; k++) {
        image->data[i * width * channels + j * channels + k] = (unsigned char)(127.5 * (1 + contrast) * (image->data[i * width * channels + j * channels + k] - 127.5) + 127.5);
      }
    }
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <input image> [output image]\n", argv[0]);
    return 1;
  }

  Image *image = read_image(argv[1]);
  if (!image) {
    fprintf(stderr, "Error reading image\n");
    return 1;
  }

  flip_image(image);
  change_brightness(image, 1.2);
  change_contrast(image, 1.5);

  if (argc > 2) {
    write_image(image, argv[2]);
  } else {
    write_image(image, "output.bmp");
  }

  free(image->data);
  free(image);

  return 0;
}