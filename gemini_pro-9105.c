//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  uint32_t width;
  uint32_t height;
  uint8_t *data;
} Image;

Image *load_image(const char *filename) {
  FILE *f = fopen(filename, "rb");
  if (!f) {
    perror("fopen");
    return NULL;
  }

  Image *img = malloc(sizeof(Image));
  if (!img) {
    perror("malloc");
    fclose(f);
    return NULL;
  }

  fread(&img->width, sizeof(uint32_t), 1, f);
  fread(&img->height, sizeof(uint32_t), 1, f);
  img->data = malloc(img->width * img->height * 3);
  if (!img->data) {
    perror("malloc");
    free(img);
    fclose(f);
    return NULL;
  }

  fread(img->data, img->width * img->height * 3, 1, f);
  fclose(f);
  return img;
}

void save_image(const Image *img, const char *filename) {
  FILE *f = fopen(filename, "wb");
  if (!f) {
    perror("fopen");
    return;
  }

  fwrite(&img->width, sizeof(uint32_t), 1, f);
  fwrite(&img->height, sizeof(uint32_t), 1, f);
  fwrite(img->data, img->width * img->height * 3, 1, f);
  fclose(f);
}

void invert_image(Image *img) {
  for (uint32_t i = 0; i < img->width * img->height * 3; i++) {
    img->data[i] = 255 - img->data[i];
  }
}

int main(int argc, char **argv) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <input.ppm> <output.ppm>\n", argv[0]);
    return 1;
  }

  Image *img = load_image(argv[1]);
  if (!img) {
    return 1;
  }

  invert_image(img);
  save_image(img, argv[2]);
  free(img->data);
  free(img);
  return 0;
}