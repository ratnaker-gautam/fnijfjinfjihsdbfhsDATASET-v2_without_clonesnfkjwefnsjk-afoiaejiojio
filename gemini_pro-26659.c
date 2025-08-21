//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH  2000
#define MAX_HEIGHT 2000
#define MAX_COLORS 256

typedef struct {
  unsigned char red;
  unsigned char green;
  unsigned char blue;
} RGB;

typedef struct {
  int width;
  int height;
  RGB pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

Image* load_image(const char* filename) {
  FILE* fp = fopen(filename, "rb");
  if (fp == NULL) {
    return NULL;
  }

  Image* image = malloc(sizeof(Image));
  if (image == NULL) {
    fclose(fp);
    return NULL;
  }

  fread(&image->width, sizeof(int), 1, fp);
  fread(&image->height, sizeof(int), 1, fp);

  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      fread(&image->pixels[j][i].red, sizeof(unsigned char), 1, fp);
      fread(&image->pixels[j][i].green, sizeof(unsigned char), 1, fp);
      fread(&image->pixels[j][i].blue, sizeof(unsigned char), 1, fp);
    }
  }

  fclose(fp);

  return image;
}

void save_image(const Image* image, const char* filename) {
  FILE* fp = fopen(filename, "wb");
  if (fp == NULL) {
    return;
  }

  fwrite(&image->width, sizeof(int), 1, fp);
  fwrite(&image->height, sizeof(int), 1, fp);

  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      fwrite(&image->pixels[j][i].red, sizeof(unsigned char), 1, fp);
      fwrite(&image->pixels[j][i].green, sizeof(unsigned char), 1, fp);
      fwrite(&image->pixels[j][i].blue, sizeof(unsigned char), 1, fp);
    }
  }

  fclose(fp);
}

void grayscale(Image* image) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      unsigned char gray = (image->pixels[j][i].red + image->pixels[j][i].green + image->pixels[j][i].blue) / 3;
      image->pixels[j][i].red = gray;
      image->pixels[j][i].green = gray;
      image->pixels[j][i].blue = gray;
    }
  }
}

void invert(Image* image) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      image->pixels[j][i].red = 255 - image->pixels[j][i].red;
      image->pixels[j][i].green = 255 - image->pixels[j][i].green;
      image->pixels[j][i].blue = 255 - image->pixels[j][i].blue;
    }
  }
}

void rotate(Image* image) {
  Image* new_image = malloc(sizeof(Image));
  if (new_image == NULL) {
    return;
  }

  new_image->width = image->height;
  new_image->height = image->width;

  for (int i = 0; i < new_image->height; i++) {
    for (int j = 0; j < new_image->width; j++) {
      new_image->pixels[j][i] = image->pixels[image->height - i - 1][j];
    }
  }

  free(image);
  *image = *new_image;
  free(new_image);
}

void blur(Image* image) {
  Image* new_image = malloc(sizeof(Image));
  if (new_image == NULL) {
    return;
  }

  new_image->width = image->width;
  new_image->height = image->height;

  for (int i = 0; i < new_image->height; i++) {
    for (int j = 0; j < new_image->width; j++) {
      int sum_red = 0;
      int sum_green = 0;
      int sum_blue = 0;
      int count = 0;

      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < image->height && j + l >= 0 && j + l < image->width) {
            sum_red += image->pixels[j + l][i + k].red;
            sum_green += image->pixels[j + l][i + k].green;
            sum_blue += image->pixels[j + l][i + k].blue;
            count++;
          }
        }
      }

      new_image->pixels[j][i].red = sum_red / count;
      new_image->pixels[j][i].green = sum_green / count;
      new_image->pixels[j][i].blue = sum_blue / count;
    }
  }

  free(image);
  *image = *new_image;
  free(new_image);
}

void sharpen(Image* image) {
  Image* new_image = malloc(sizeof(Image));
  if (new_image == NULL) {
    return;
  }

  new_image->width = image->width;
  new_image->height = image->height;

  for (int i = 0; i < new_image->height; i++) {
    for (int j = 0; j < new_image->width; j++) {
      int sum_red = 0;
      int sum_green = 0;
      int sum_blue = 0;
      int count = 0;

      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < image->height && j + l >= 0 && j + l < image->width) {
            sum_red += image->pixels[j + l][i + k].red * ((k == 0 && l == 0) ? 2 : -1);
            sum_green += image->pixels[j + l][i + k].green * ((k == 0 && l == 0) ? 2 : -1);
            sum_blue += image->pixels[j + l][i + k].blue * ((k == 0 && l == 0) ? 2 : -1);
            count++;
          }
        }
      }

      new_image->pixels[j][i].red = sum_red / count;
      new_image->pixels[j][i].green = sum_green / count;
      new_image->pixels[j][i].blue = sum_blue / count;
    }
  }

  free(image);
  *image = *new_image;
  free(new_image);
}

int main(int argc, char** argv) {
  if (argc < 3) {
    printf("Usage: %s <input_image> <output_image>\n", argv[0]);
    return 1;
  }

  Image* image = load_image(argv[1]);
  if (image == NULL) {
    printf("Error loading image %s\n", argv[1]);
    return 1;
  }

  // Apply some image processing effects
  grayscale(image);
  invert(image);
  rotate(image);
  blur(image);
  sharpen(image);

  // Save the processed image
  save_image(image, argv[2]);

  free(image);

  return 0;
}