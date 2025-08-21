//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MSG_SIZE 1024

int main() {
  char img[MAX_MSG_SIZE] = "";
  char msg[MAX_MSG_SIZE] = "This is a secret message embedded within the image.";

  // Embed message into image
   EmbedMessage(img, msg);

  // Extract message from image
  ExtractMessage(img, msg);

  // Print extracted message
  printf("%s\n", msg);

  return 0;
}

void EmbedMessage(char *img, char *msg) {
  int i = 0;
  int msgLen = strlen(msg);

  // Calculate the number of hidden bits required for the message length
  int numBits = (msgLen + 7) / 8;

  // Allocate memory for the hidden bits
  img = (char *)realloc(img, MAX_MSG_SIZE + numBits);

  // Embed the message bit by bit into the image
  for (i = 0; i < msgLen; i++) {
    int bit = msg[i] & 1;
    img[i] ^= bit;
  }

  // Set the remaining bits in the image to 0
  for (i = msgLen; i < MAX_MSG_SIZE + numBits; i++) {
    img[i] = 0;
  }
}

void ExtractMessage(char *img, char *msg) {
  int i = 0;
  int numBits = (strlen(msg) + 7) / 8;

  // Extract the message bit by bit from the image
  for (i = 0; i < numBits; i++) {
    int bit = img[i] & 1;
    msg[i] = bit;
  }

  // Remove the trailing 0s from the extracted message
  msg[strlen(msg) - 1] = '\0';
}