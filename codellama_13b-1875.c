//Code Llama-13B DATASET v1.0 Category: Image Steganography ; Style: Alan Turing
// A unique C Image Steganography example program in Alan Turing style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to encode a message in an image
bool encodeMessage(char* imagePath, char* message, int messageLength) {
  // Open the image file
  FILE* imageFile = fopen(imagePath, "r");
  if (imageFile == NULL) {
    printf("Error opening image file.\n");
    return false;
  }

  // Read the image file and extract the pixel values
  unsigned char* pixelValues = malloc(3 * sizeof(unsigned char));
  int width = 0, height = 0;
  while (fread(pixelValues, 3, 1, imageFile) == 1) {
    width++;
    if (pixelValues[0] == 0xFF && pixelValues[1] == 0xD8 && pixelValues[2] == 0xFF) {
      height++;
    }
  }

  // Encode the message in the image
  int messageIndex = 0;
  for (int i = 0; i < width * height; i++) {
    fseek(imageFile, i * 3, SEEK_SET);
    fread(pixelValues, 3, 1, imageFile);
    if (isalpha(pixelValues[0])) {
      pixelValues[0] = toupper(pixelValues[0]);
      pixelValues[1] = toupper(pixelValues[1]);
      pixelValues[2] = toupper(pixelValues[2]);
      pixelValues[0] ^= message[messageIndex];
      pixelValues[1] ^= message[messageIndex];
      pixelValues[2] ^= message[messageIndex];
      messageIndex++;
    }
    fseek(imageFile, i * 3, SEEK_SET);
    fwrite(pixelValues, 3, 1, imageFile);
  }

  // Close the image file
  fclose(imageFile);

  return true;
}

// Function to decode a message from an image
bool decodeMessage(char* imagePath, char* message, int messageLength) {
  // Open the image file
  FILE* imageFile = fopen(imagePath, "r");
  if (imageFile == NULL) {
    printf("Error opening image file.\n");
    return false;
  }

  // Read the image file and extract the pixel values
  unsigned char* pixelValues = malloc(3 * sizeof(unsigned char));
  int width = 0, height = 0;
  while (fread(pixelValues, 3, 1, imageFile) == 1) {
    width++;
    if (pixelValues[0] == 0xFF && pixelValues[1] == 0xD8 && pixelValues[2] == 0xFF) {
      height++;
    }
  }

  // Decode the message from the image
  int messageIndex = 0;
  for (int i = 0; i < width * height; i++) {
    fseek(imageFile, i * 3, SEEK_SET);
    fread(pixelValues, 3, 1, imageFile);
    if (isalpha(pixelValues[0])) {
      pixelValues[0] = toupper(pixelValues[0]);
      pixelValues[1] = toupper(pixelValues[1]);
      pixelValues[2] = toupper(pixelValues[2]);
      message[messageIndex] = pixelValues[0] ^ pixelValues[1] ^ pixelValues[2];
      messageIndex++;
    }
  }

  // Close the image file
  fclose(imageFile);

  return true;
}

// Main function
int main() {
  // Encode a message in an image
  char* imagePath = "image.jpg";
  char* message = "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG";
  int messageLength = strlen(message);
  bool success = encodeMessage(imagePath, message, messageLength);
  if (!success) {
    printf("Error encoding message in image.\n");
    return 1;
  }

  // Decode the message from the image
  char* decodedMessage = malloc(messageLength * sizeof(char));
  success = decodeMessage(imagePath, decodedMessage, messageLength);
  if (!success) {
    printf("Error decoding message from image.\n");
    return 1;
  }

  // Print the decoded message
  printf("Decoded message: %s\n", decodedMessage);

  return 0;
}