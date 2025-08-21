//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMG_WIDTH 512
#define IMG_HEIGHT 512

unsigned char img[IMG_WIDTH][IMG_HEIGHT];

void load_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("fopen");
    exit(1);
  }

  fread(img, sizeof(img), 1, fp);
  fclose(fp);
}

void save_image(const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    perror("fopen");
    exit(1);
  }

  fwrite(img, sizeof(img), 1, fp);
  fclose(fp);
}

void embed_watermark(const char *watermark) {
  int watermark_len = strlen(watermark);
  int watermark_pos = 0;

  for (int i = 0; i < IMG_WIDTH; i++) {
    for (int j = 0; j < IMG_HEIGHT; j++) {
      if (watermark_pos < watermark_len) {
        img[i][j] = img[i][j] & 0xF0 | watermark[watermark_pos] & 0x0F;
        watermark_pos++;
      }
    }
  }
}

char *extract_watermark() {
  char *watermark = malloc(IMG_WIDTH * IMG_HEIGHT / 4 + 1);
  int watermark_len = 0;

  for (int i = 0; i < IMG_WIDTH; i++) {
    for (int j = 0; j < IMG_HEIGHT; j++) {
      watermark[watermark_len++] = img[i][j] & 0x0F;
    }
  }

  watermark[watermark_len] = '\0';
  return watermark;
}

int main() {
  load_image("image.bmp");
  embed_watermark("SURVIVE");
  save_image("watermarked.bmp");

  char *watermark = extract_watermark();
  printf("Extracted watermark: %s\n", watermark);
  free(watermark);

  return 0;
}