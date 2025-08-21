//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255

// Read image
int read_image(char* filename, unsigned char* image) {
  FILE* fp = fopen(filename, "rb");
  if (fp == NULL) {
    printf("Error: Failed to open file %s\n", filename);
    exit(1);
  }

  fseek(fp, 0, SEEK_END);
  int size = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  fread(image, size, 1, fp);
  fclose(fp);

  return 0;
}

// Write image
int write_image(char* filename, unsigned char* image) {
  FILE* fp = fopen(filename, "wb");
  if (fp == NULL) {
    printf("Error: Failed to open file %s\n", filename);
    exit(1);
  }

  fwrite(image, WIDTH * HEIGHT, 1, fp);
  fclose(fp);

  return 0;
}

// Apply watermark
int apply_watermark(unsigned char* image, char* watermark) {
  int watermark_size = strlen(watermark);
  int watermark_index = 0;

  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (i % watermark_size == 0) {
      image[i] = toupper(watermark[watermark_index]) - 'A' + 1;
      watermark_index++;
      if (watermark_index >= watermark_size) {
        watermark_index = 0;
      }
    } else {
      image[i] = rand() % MAX_VALUE + 1;
    }
  }

  return 0;
}

// Main function
int main() {
  srand(time(NULL));

  unsigned char image[WIDTH * HEIGHT];

  // Read image
  if (read_image("image.bmp", image)!= 0) {
    return 1;
  }

  // Apply watermark
  char watermark[] = "WATERMARK";
  apply_watermark(image, watermark);

  // Write watermarked image
  if (write_image("watermarked_image.bmp", image)!= 0) {
    return 1;
  }

  printf("Watermark applied successfully!\n");

  return 0;
}