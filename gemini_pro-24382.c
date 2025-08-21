//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
  unsigned char *data;
  int width;
  int height;
  int depth;
} Image;

Image *read_image(char *filename) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    fprintf(stderr, "Error: could not open file %s\n", filename);
    return NULL;
  }

  Image *image = malloc(sizeof(Image));
  if (!image) {
    fprintf(stderr, "Error: could not allocate memory for image\n");
    fclose(file);
    return NULL;
  }

  // Read the file header.
  unsigned char header[54];
  if (fread(header, sizeof(header), 1, file) != 1) {
    fprintf(stderr, "Error: could not read file header\n");
    fclose(file);
    free(image);
    return NULL;
  }

  // Check the file type.
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: file is not a BMP file\n");
    fclose(file);
    free(image);
    return NULL;
  }

  // Read the image dimensions.
  image->width = *(int *)&header[18];
  image->height = *(int *)&header[22];

  // Check the image depth.
  image->depth = *(int *)&header[28];
  if (image->depth != 24) {
    fprintf(stderr, "Error: image is not a 24-bit BMP file\n");
    fclose(file);
    free(image);
    return NULL;
  }

  // Read the image data.
  image->data = malloc(image->width * image->height * 3);
  if (!image->data) {
    fprintf(stderr, "Error: could not allocate memory for image data\n");
    fclose(file);
    free(image);
    return NULL;
  }
  if (fread(image->data, image->width * image->height * 3, 1, file) != 1) {
    fprintf(stderr, "Error: could not read image data\n");
    fclose(file);
    free(image->data);
    free(image);
    return NULL;
  }

  fclose(file);
  return image;
}

void write_image(Image *image, char *filename) {
  FILE *file = fopen(filename, "wb");
  if (!file) {
    fprintf(stderr, "Error: could not open file %s\n", filename);
    return;
  }

  // Write the file header.
  unsigned char header[54];
  memset(header, 0, sizeof(header));
  header[0] = 'B';
  header[1] = 'M';
  *(int *)&header[18] = image->width;
  *(int *)&header[22] = image->height;
  *(int *)&header[28] = 24;
  fwrite(header, sizeof(header), 1, file);

  // Write the image data.
  fwrite(image->data, image->width * image->height * 3, 1, file);

  fclose(file);
}

void embed_watermark(Image *image, char *watermark) {
  int i, j, k;
  int watermark_length = strlen(watermark);
  for (i = 0; i < watermark_length; i++) {
    for (j = 0; j < 8; j++) {
      int bit = (watermark[i] >> j) & 1;
      for (k = 0; k < 3; k++) {
        image->data[i * 8 * 3 + j * 3 + k] =
            image->data[i * 8 * 3 + j * 3 + k] & ~1 | bit;
      }
    }
  }
}

char *extract_watermark(Image *image) {
  int i, j, k;
  int watermark_length = image->width * image->height / 8 / 3;
  char *watermark = malloc(watermark_length + 1);
  if (!watermark) {
    fprintf(stderr, "Error: could not allocate memory for watermark\n");
    return NULL;
  }
  for (i = 0; i < watermark_length; i++) {
    for (j = 0; j < 8; j++) {
      int bit = 0;
      for (k = 0; k < 3; k++) {
        bit |= (image->data[i * 8 * 3 + j * 3 + k] & 1) << j;
      }
      watermark[i] |= bit << j;
    }
  }
  watermark[watermark_length] = '\0';
  return watermark;
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    fprintf(stderr,
            "Usage: %s <input image> <output image> <watermark>\n", argv[0]);
    return 1;
  }

  Image *image = read_image(argv[1]);
  if (!image) {
    return 1;
  }

  embed_watermark(image, argv[3]);

  write_image(image, argv[2]);

  free(image->data);
  free(image);

  return 0;
}