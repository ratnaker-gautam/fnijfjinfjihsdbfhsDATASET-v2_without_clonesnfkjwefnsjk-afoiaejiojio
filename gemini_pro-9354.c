//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMG_WIDTH 512
#define IMG_HEIGHT 512
#define HIDDEN_MSG_LEN 100

void embed_watermark(unsigned char *img, const char *msg);
void extract_watermark(unsigned char *img, char *msg);

int main() {
  // Load the original image
  unsigned char img[IMG_WIDTH * IMG_HEIGHT];
  FILE *fp = fopen("original.bmp", "rb");
  fread(img, sizeof(unsigned char), IMG_WIDTH * IMG_HEIGHT, fp);
  fclose(fp);

  // Load the hidden message
  char msg[HIDDEN_MSG_LEN];
  FILE *fp_msg = fopen("hidden.txt", "r");
  fread(msg, sizeof(char), HIDDEN_MSG_LEN, fp_msg);
  fclose(fp_msg);

  // Embed the watermark in the image
  embed_watermark(img, msg);

  // Save the watermarked image
  fp = fopen("watermarked.bmp", "wb");
  fwrite(img, sizeof(unsigned char), IMG_WIDTH * IMG_HEIGHT, fp);
  fclose(fp);

  // Extract the watermark from the watermarked image
  char extracted_msg[HIDDEN_MSG_LEN];
  extract_watermark(img, extracted_msg);

  // Compare the extracted watermark with the original message
  if (strcmp(extracted_msg, msg) == 0) {
    printf("Watermark extraction successful!\n");
  } else {
    printf("Watermark extraction failed!\n");
  }

  return 0;
}

void embed_watermark(unsigned char *img, const char *msg) {
  // Convert the message to binary
  unsigned char msg_bin[HIDDEN_MSG_LEN * 8];
  for (int i = 0; i < HIDDEN_MSG_LEN; i++) {
    for (int j = 0; j < 8; j++) {
      msg_bin[i * 8 + j] = (msg[i] >> j) & 1;
    }
  }

  // Embed the binary message in the image
  int bit_index = 0;
  for (int i = 0; i < IMG_WIDTH * IMG_HEIGHT; i++) {
    if (bit_index < HIDDEN_MSG_LEN * 8) {
      img[i] ^= msg_bin[bit_index];
      bit_index++;
    }
  }
}

void extract_watermark(unsigned char *img, char *msg) {
  // Extract the binary message from the image
  unsigned char msg_bin[HIDDEN_MSG_LEN * 8];
  int bit_index = 0;
  for (int i = 0; i < IMG_WIDTH * IMG_HEIGHT; i++) {
    if (bit_index < HIDDEN_MSG_LEN * 8) {
      msg_bin[bit_index] = img[i] & 1;
      bit_index++;
    }
  }

  // Convert the binary message to text
  for (int i = 0; i < HIDDEN_MSG_LEN; i++) {
    char c = 0;
    for (int j = 0; j < 8; j++) {
      c |= msg_bin[i * 8 + j] << j;
    }
    msg[i] = c;
  }
}