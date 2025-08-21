//GEMINI-pro DATASET v1.0 Category: QR code reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

typedef unsigned char byte;

typedef struct {
  int width;
  int height;
  byte *data;
} Bitmap;

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point p1;
  Point p2;
} Line;

typedef struct {
  Line l1;
  Line l2;
  Line l3;
  Line l4;
} Rectangle;

Bitmap *read_bitmap(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file %s\n", filename);
    return NULL;
  }

  // Read the header
  byte header[54];
  if (fread(header, sizeof(header), 1, fp) != 1) {
    fprintf(stderr, "Error reading header from file %s\n", filename);
    fclose(fp);
    return NULL;
  }

  // Check if the file is a BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: file %s is not a BMP file\n", filename);
    fclose(fp);
    return NULL;
  }

  // Get the width and height of the image
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Allocate memory for the image data
  byte *data = (byte *)malloc(width * height * 3);
  if (data == NULL) {
    fprintf(stderr, "Error allocating memory for image data\n");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  if (fread(data, width * height * 3, 1, fp) != 1) {
    fprintf(stderr, "Error reading image data from file %s\n", filename);
    free(data);
    fclose(fp);
    return NULL;
  }

  fclose(fp);

  // Create a Bitmap struct
  Bitmap *bitmap = (Bitmap *)malloc(sizeof(Bitmap));
  if (bitmap == NULL) {
    fprintf(stderr, "Error allocating memory for Bitmap struct\n");
    free(data);
    return NULL;
  }

  bitmap->width = width;
  bitmap->height = height;
  bitmap->data = data;

  return bitmap;
}

void free_bitmap(Bitmap *bitmap) {
  free(bitmap->data);
  free(bitmap);
}

void print_bitmap(Bitmap *bitmap) {
  for (int y = 0; y < bitmap->height; y++) {
    for (int x = 0; x < bitmap->width; x++) {
      printf("%02x", bitmap->data[y * bitmap->width * 3 + x * 3]);
    }
    printf("\n");
  }
}

bool is_black(Bitmap *bitmap, int x, int y) {
  return bitmap->data[y * bitmap->width * 3 + x * 3] == 0;
}

bool is_white(Bitmap *bitmap, int x, int y) {
  return bitmap->data[y * bitmap->width * 3 + x * 3] == 255;
}

int count_black_pixels(Bitmap *bitmap) {
  int count = 0;
  for (int y = 0; y < bitmap->height; y++) {
    for (int x = 0; x < bitmap->width; x++) {
      if (is_black(bitmap, x, y)) {
        count++;
      }
    }
  }
  return count;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  Bitmap *bitmap = read_bitmap(argv[1]);
  if (bitmap == NULL) {
    return 1;
  }

  int black_pixels = count_black_pixels(bitmap);
  printf("The image '%s' has %d black pixels.\n", argv[1], black_pixels);

  free_bitmap(bitmap);
  return 0;
}