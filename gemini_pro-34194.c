//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Magic numbers
#define MAGIC0 0x42424242
#define MAGIC1 0x41414141

// Embed watermark in image data
int embed(unsigned char *img, int len, const unsigned char *wm, int wlen) {
  if (len < wlen) return -1;
  int i, j, k;
  for (i = 0, j = 0; i < len && j < wlen; i++) {
    k = i % 3;
    if (img[i] & 1) img[i] |= 0x1 << (k & 1);
    else img[i] &= ~(0x1 << (k & 1));
    if (wm[j] & 1) img[i] |= 0x2 << (k & 1);
    else img[i] &= ~(0x2 << (k & 1));
    j++;
  }
  return 0;
}

// Extract watermark from image data
int extract(unsigned char *img, int len, unsigned char *wm, int wlen) {
  int i, j, k;
  for (i = 0, j = 0; i < len && j < wlen; i++) {
    k = i % 3;
    wm[j] = (img[i] >> (k & 1)) & 1;
    j++;
  }
  return 0;
}

// Format watermark string
int format_wm(const char *wm, unsigned char *f, int len) {
  int i, j;
  for (i = 0, j = 0; i < len && wm[j]; i++) {
    switch (wm[j]) {
    case '0': f[i] = 0x00; j++; break;
    case '1': f[i] = 0xff; j++; break;
    default: return -1;
    }
  }
  return 0;
}

// Example usage
int main() {
  // Image data
  unsigned char img[] = {0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00};
  int len = sizeof(img);

  // Watermark string
  char *wm = "10011010";

  // Formatted watermark
  unsigned char f[strlen(wm) / 2];
  if (format_wm(wm, f, strlen(wm) / 2)) {
    printf("Invalid watermark string.\n");
    return -1;
  }

  // Embed watermark
  if (embed(img, len, f, strlen(wm) / 2)) {
    printf("Watermark embedding failed.\n");
    return -1;
  }

  // Extract watermark
  unsigned char e[strlen(wm) / 2];
  if (extract(img, len, e, strlen(wm) / 2)) {
    printf("Watermark extraction failed.\n");
    return -1;
  }

  // Check watermark
  if (memcmp(f, e, strlen(wm) / 2)) {
    printf("Watermark verification failed.\n");
    return -1;
  }

  // Success
  printf("Watermark successfully embedded and extracted.\n");
  return 0;
}