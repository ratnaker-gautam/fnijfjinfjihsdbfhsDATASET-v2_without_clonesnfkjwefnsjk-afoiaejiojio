//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 512
#define HEIGHT 512
#define CHANNELS 3
#define MAX_BIT_DEPTH 8

typedef struct {
  unsigned char r, g, b;
} pixel;

typedef struct {
  pixel data[WIDTH][HEIGHT];
} image;

void read_image(image *img, char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("Error opening file");
    exit(1);
  }

  fread(img->data, sizeof(pixel), WIDTH * HEIGHT, fp);
  fclose(fp);
}

void write_image(image *img, char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    perror("Error opening file");
    exit(1);
  }

  fwrite(img->data, sizeof(pixel), WIDTH * HEIGHT, fp);
  fclose(fp);
}

void embed_watermark(image *img, char *watermark) {
  int bit_depth = MAX_BIT_DEPTH;
  int bit_mask = (1 << bit_depth) - 1;

  int watermark_len = strlen(watermark);
  int watermark_index = 0;

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      pixel *p = &img->data[i][j];

      // Embed the watermark in the least significant bits of the pixel's red channel
      p->r &= ~bit_mask;
      p->r |= watermark[watermark_index] & bit_mask;

      watermark_index++;
      if (watermark_index >= watermark_len) {
        watermark_index = 0;
      }
    }
  }
}

void extract_watermark(image *img, char *watermark) {
  int bit_depth = MAX_BIT_DEPTH;
  int bit_mask = (1 << bit_depth) - 1;

  int watermark_len = strlen(watermark);
  int watermark_index = 0;

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      pixel *p = &img->data[i][j];

      // Extract the watermark from the least significant bits of the pixel's red channel
      watermark[watermark_index] = p->r & bit_mask;

      watermark_index++;
      if (watermark_index >= watermark_len) {
        watermark_index = 0;
      }
    }
  }
}

int main() {
  char *input_filename = "input.bmp";
  char *output_filename = "output.bmp";
  char *watermark = "Secret message";

  image img;
  read_image(&img, input_filename);

  embed_watermark(&img, watermark);

  write_image(&img, output_filename);

  printf("Watermarked image saved as %s\n", output_filename);

  return 0;
}