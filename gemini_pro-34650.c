//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned char *data;
  int width, height;
} Image;

Image *load_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("fopen");
    return NULL;
  }

  // Read the header
  unsigned char header[14];
  if (fread(header, 14, 1, fp) != 1) {
    perror("fread");
    fclose(fp);
    return NULL;
  }

  // Check if it's a BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Not a BMP file\n");
    fclose(fp);
    return NULL;
  }

  // Read the dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Allocate memory for the image data
  Image *image = malloc(sizeof(Image));
  image->width = width;
  image->height = height;
  image->data = malloc(width * height * 3);

  // Read the image data
  if (fread(image->data, width * height * 3, 1, fp) != 1) {
    perror("fread");
    fclose(fp);
    free(image);
    return NULL;
  }

  fclose(fp);
  return image;
}

void free_image(Image *image) {
  free(image->data);
  free(image);
}

void flip_image(Image *image) {
  for (int i = 0; i < image->height / 2; i++) {
    for (int j = 0; j < image->width; j++) {
      for (int k = 0; k < 3; k++) {
        unsigned char tmp = image->data[i * image->width * 3 + j * 3 + k];
        image->data[i * image->width * 3 + j * 3 + k] = image->data[(image->height - 1 - i) * image->width * 3 + j * 3 + k];
        image->data[(image->height - 1 - i) * image->width * 3 + j * 3 + k] = tmp;
      }
    }
  }
}

void change_brightness_contrast(Image *image, int brightness, int contrast) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      for (int k = 0; k < 3; k++) {
        int value = image->data[i * image->width * 3 + j * 3 + k] + brightness;
        value = value * contrast / 100;
        if (value < 0) {
          value = 0;
        } else if (value > 255) {
          value = 255;
        }
        image->data[i * image->width * 3 + j * 3 + k] = value;
      }
    }
  }
}

void save_image(Image *image, const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    perror("fopen");
    return;
  }

  // Write the header
  unsigned char header[14];
  header[0] = 'B';
  header[1] = 'M';
  *(int *)&header[2] = image->width * image->height * 3 + 14;
  *(int *)&header[6] = 0;
  *(int *)&header[10] = 14;
  *(int *)&header[14] = 40;
  if (fwrite(header, 14, 1, fp) != 1) {
    perror("fwrite");
    fclose(fp);
    return;
  }

  // Write the dimensions
  *(int *)&header[18] = image->width;
  *(int *)&header[22] = image->height;
  if (fwrite(header, 14, 1, fp) != 1) {
    perror("fwrite");
    fclose(fp);
    return;
  }

  // Write the image data
  if (fwrite(image->data, image->width * image->height * 3, 1, fp) != 1) {
    perror("fwrite");
    fclose(fp);
    return;
  }

  fclose(fp);
}

int main() {
  Image *image = load_image("image.bmp");
  if (!image) {
    return 1;
  }

  // Flip the image
  flip_image(image);

  // Change the brightness and contrast
  change_brightness_contrast(image, 50, 150);

  // Save the image
  save_image(image, "output.bmp");

  free_image(image);
  return 0;
}