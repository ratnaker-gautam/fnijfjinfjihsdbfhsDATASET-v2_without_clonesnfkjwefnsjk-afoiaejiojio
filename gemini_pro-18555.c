//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
  unsigned char red;
  unsigned char green;
  unsigned char blue;
} Pixel;

typedef struct {
  int width;
  int height;
  Pixel pixels[MAX_WIDTH * MAX_HEIGHT];
} Image;

Image* load_image(const char* filename) {
  FILE* file = fopen(filename, "rb");
  if (file == NULL) {
    return NULL;
  }

  Image* image = malloc(sizeof(Image));
  if (image == NULL) {
    fclose(file);
    return NULL;
  }

  fscanf(file, "P3\n%d %d\n255\n", &image->width, &image->height);

  for (int i = 0; i < image->width * image->height; i++) {
    fscanf(file, "%hhu %hhu %hhu\n", &image->pixels[i].red, &image->pixels[i].green, &image->pixels[i].blue);
  }

  fclose(file);

  return image;
}

void save_image(const Image* image, const char* filename) {
  FILE* file = fopen(filename, "wb");
  if (file == NULL) {
    return;
  }

  fprintf(file, "P3\n%d %d\n255\n", image->width, image->height);

  for (int i = 0; i < image->width * image->height; i++) {
    fprintf(file, "%hhu %hhu %hhu\n", image->pixels[i].red, image->pixels[i].green, image->pixels[i].blue);
  }

  fclose(file);
}

void flip_image_horizontally(Image* image) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width / 2; j++) {
      Pixel temp = image->pixels[i * image->width + j];
      image->pixels[i * image->width + j] = image->pixels[i * image->width + image->width - 1 - j];
      image->pixels[i * image->width + image->width - 1 - j] = temp;
    }
  }
}

void flip_image_vertically(Image* image) {
  for (int i = 0; i < image->height / 2; i++) {
    for (int j = 0; j < image->width; j++) {
      Pixel temp = image->pixels[i * image->width + j];
      image->pixels[i * image->width + j] = image->pixels[(image->height - 1 - i) * image->width + j];
      image->pixels[(image->height - 1 - i) * image->width + j] = temp;
    }
  }
}

void change_brightness_contrast(Image* image, double brightness, double contrast) {
  for (int i = 0; i < image->width * image->height; i++) {
    image->pixels[i].red = (unsigned char)(image->pixels[i].red * contrast + brightness);
    image->pixels[i].green = (unsigned char)(image->pixels[i].green * contrast + brightness);
    image->pixels[i].blue = (unsigned char)(image->pixels[i].blue * contrast + brightness);
  }
}

int main() {
  Image* image = load_image("image.ppm");
  if (image == NULL) {
    return 1;
  }

  flip_image_horizontally(image);
  flip_image_vertically(image);
  change_brightness_contrast(image, 0.5, 1.2);

  save_image(image, "output.ppm");

  free(image);

  return 0;
}