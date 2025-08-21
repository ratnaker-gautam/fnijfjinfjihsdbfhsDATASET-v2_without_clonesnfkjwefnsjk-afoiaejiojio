//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_WIDTH  1024
#define MAX_HEIGHT 1024
#define MAX_LAYERS 16

typedef struct {
  unsigned char r, g, b, a;
} Pixel;

typedef struct {
  int width, height;
  Pixel data[MAX_WIDTH * MAX_HEIGHT];
} Layer;

typedef struct {
  int num_layers;
  Layer layers[MAX_LAYERS];
} Image;

Image *new_image(int width, int height) {
  Image *image = malloc(sizeof(Image));
  image->num_layers = 0;
  image->layers[0].width = width;
  image->layers[0].height = height;
  memset(image->layers[0].data, 0, sizeof(Pixel) * width * height);
  return image;
}

void free_image(Image *image) {
  for (int i = 0; i < image->num_layers; i++) {
    free(image->layers[i].data);
  }
  free(image);
}

void add_layer(Image *image) {
  if (image->num_layers == MAX_LAYERS) {
    printf("Error: Maximum number of layers reached.\n");
    return;
  }
  image->num_layers++;
  image->layers[image->num_layers - 1].width = image->layers[0].width;
  image->layers[image->num_layers - 1].height = image->layers[0].height;
  memset(image->layers[image->num_layers - 1].data, 0, sizeof(Pixel) * image->layers[0].width * image->layers[0].height);
}

void remove_layer(Image *image, int index) {
  if (index < 0 || index >= image->num_layers) {
    printf("Error: Invalid layer index.\n");
    return;
  }
  for (int i = index + 1; i < image->num_layers; i++) {
    image->layers[i - 1] = image->layers[i];
  }
  image->num_layers--;
}

void set_pixel(Image *image, int layer, int x, int y, Pixel pixel) {
  if (x < 0 || x >= image->layers[layer].width || y < 0 || y >= image->layers[layer].height) {
    printf("Error: Out of bounds pixel coordinates.\n");
    return;
  }
  image->layers[layer].data[y * image->layers[layer].width + x] = pixel;
}

Pixel get_pixel(Image *image, int layer, int x, int y) {
  if (x < 0 || x >= image->layers[layer].width || y < 0 || y >= image->layers[layer].height) {
    printf("Error: Out of bounds pixel coordinates.\n");
    return (Pixel){0, 0, 0, 0};
  }
  return image->layers[layer].data[y * image->layers[layer].width + x];
}

void merge_layers(Image *image) {
  for (int i = 1; i < image->num_layers; i++) {
    for (int y = 0; y < image->layers[i].height; y++) {
      for (int x = 0; x < image->layers[i].width; x++) {
        Pixel pixel = get_pixel(image, i, x, y);
        Pixel background = get_pixel(image, 0, x, y);
        pixel.a = (unsigned char)(pixel.a + background.a * (1.0 - pixel.a / 255.0));
        set_pixel(image, 0, x, y, pixel);
      }
    }
  }
  for (int i = 1; i < image->num_layers; i++) {
    remove_layer(image, i);
  }
}

void save_image(Image *image, const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    printf("Error: Could not open file for writing.\n");
    return;
  }
  fprintf(fp, "P3\n");
  fprintf(fp, "%d %d\n", image->layers[0].width, image->layers[0].height);
  fprintf(fp, "255\n");
  for (int y = 0; y < image->layers[0].height; y++) {
    for (int x = 0; x < image->layers[0].width; x++) {
      Pixel pixel = get_pixel(image, 0, x, y);
      fprintf(fp, "%d %d %d ", pixel.r, pixel.g, pixel.b);
    }
    fprintf(fp, "\n");
  }
  fclose(fp);
}

int main() {
  Image *image = new_image(512, 512);

  // Create a new layer and draw a circle on it.
  add_layer(image);
  for (int y = 0; y < image->layers[1].height; y++) {
    for (int x = 0; x < image->layers[1].width; x++) {
      int dx = x - image->layers[1].width / 2;
      int dy = y - image->layers[1].height / 2;
      if (dx * dx + dy * dy < image->layers[1].height * image->layers[1].height / 4) {
        set_pixel(image, 1, x, y, (Pixel){255, 0, 0, 255});
      }
    }
  }

  // Create a new layer and draw a rectangle on it.
  add_layer(image);
  for (int y = 0; y < image->layers[2].height; y++) {
    for (int x = 0; x < image->layers[2].width; x++) {
      if (x > image->layers[2].width / 4 && x < 3 * image->layers[2].width / 4 && y > image->layers[2].height / 4 && y < 3 * image->layers[2].height / 4) {
        set_pixel(image, 2, x, y, (Pixel){0, 255, 0, 255});
      }
    }
  }

  // Merge the layers.
  merge_layers(image);

  // Save the image to a file.
  save_image(image, "output.ppm");

  // Free the image.
  free_image(image);

  return 0;
}