//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned char *data;
  int width;
  int height;
  int channels;
} Image;

typedef struct {
  char *text;
  int length;
} Watermark;

void embedWatermark(Image *image, Watermark *watermark) {
  int i, j, k, l;
  int bitOffset = 0;
  for (i = 0; i < image->height; i++) {
    for (j = 0; j < image->width; j++) {
      for (k = 0; k < image->channels; k++) {
        for (l = 0; l < 8; l++) {
          if (bitOffset < watermark->length) {
            int bit = (watermark->text[bitOffset / 8] >> (7 - (bitOffset % 8))) & 1;
            image->data[i * image->width * image->channels + j * image->channels + k] =
                (image->data[i * image->width * image->channels + j * image->channels + k] & 0xFE) | bit;
            bitOffset++;
          }
        }
      }
    }
  }
}

Watermark *extractWatermark(Image *image) {
  int i, j, k, l;
  int bitOffset = 0;
  Watermark *watermark = malloc(sizeof(Watermark));
  watermark->text = malloc(image->width * image->height * image->channels / 8);
  for (i = 0; i < image->height; i++) {
    for (j = 0; j < image->width; j++) {
      for (k = 0; k < image->channels; k++) {
        for (l = 0; l < 8; l++) {
          if (bitOffset < watermark->length) {
            int bit = image->data[i * image->width * image->channels + j * image->channels + k] & 1;
            watermark->text[bitOffset / 8] |= (bit << (7 - (bitOffset % 8)));
            bitOffset++;
          }
        }
      }
    }
  }
  return watermark;
}

int main() {
  Image image;
  Watermark watermark;

  image.width = 512;
  image.height = 512;
  image.channels = 3;
  image.data = malloc(image.width * image.height * image.channels);

  watermark.text = "This is a secret watermark";
  watermark.length = strlen(watermark.text);

  embedWatermark(&image, &watermark);

  Watermark *extractedWatermark = extractWatermark(&image);

  printf("Extracted watermark: %s\n", extractedWatermark->text);

  free(image.data);
  free(watermark.text);
  free(extractedWatermark);

  return 0;
}