//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

int main(int argc, char **argv) {
  if (argc != 4) {
    printf("Usage: %s <image> <message> <output>\n", argv[0]);
    return 1;
  }

  FILE *image = fopen(argv[1], "rb");
  if (!image) {
    printf("Error opening image file.\n");
    return 1;
  }

  fseek(image, 0, SEEK_END);
  long imageSize = ftell(image);
  rewind(image);

  byte *imageData = malloc(imageSize);
  if (!imageData) {
    printf("Error allocating memory for image data.\n");
    fclose(image);
    return 1;
  }

  fread(imageData, 1, imageSize, image);
  fclose(image);

  FILE *message = fopen(argv[2], "rb");
  if (!message) {
    printf("Error opening message file.\n");
    free(imageData);
    return 1;
  }

  fseek(message, 0, SEEK_END);
  long messageSize = ftell(message);
  rewind(message);

  if (messageSize > imageSize) {
    printf("Error: Message is too large for image.\n");
    free(imageData);
    fclose(message);
    return 1;
  }

  byte *messageData = malloc(messageSize);
  if (!messageData) {
    printf("Error allocating memory for message data.\n");
    free(imageData);
    fclose(message);
    return 1;
  }

  fread(messageData, 1, messageSize, message);
  fclose(message);

  for (long i = 0; i < messageSize; i++) {
    imageData[i] |= messageData[i];
  }

  FILE *output = fopen(argv[3], "wb");
  if (!output) {
    printf("Error opening output file.\n");
    free(imageData);
    free(messageData);
    return 1;
  }

  fwrite(imageData, 1, imageSize, output);
  fclose(output);

  free(imageData);
  free(messageData);

  printf("Message hidden in image.\n");
  return 0;
}