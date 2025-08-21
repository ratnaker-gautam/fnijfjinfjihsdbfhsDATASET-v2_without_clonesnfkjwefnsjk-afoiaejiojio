//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: funny
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

// Hide a secret message inside an image.
void hide_message(char *image_file, char *message) {
  // Open the image file.
  FILE *image = fopen(image_file, "rb");
  if (image == NULL) {
    printf("Error: could not open image file.\n");
    exit(1);
  }

  // Read the image header.
  byte header[54];
  fread(header, 54, 1, image);

  // Get the image dimensions.
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Get the message length.
  int message_length = strlen(message);

  // Check if the message is too long to fit in the image.
  if (message_length > width * height * 3) {
    printf("Error: message is too long to fit in image.\n");
    exit(1);
  }

  // Convert the message to binary.
  byte message_binary[message_length * 8];
  for (int i = 0; i < message_length; i++) {
    for (int j = 0; j < 8; j++) {
      message_binary[i * 8 + j] = (message[i] >> j) & 1;
    }
  }

  // Hide the message in the image.
  int index = 0;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      for (int k = 0; k < 3; k++) {
        // Get the current pixel value.
        byte pixel = fgetc(image);

        // Modify the least significant bit of the pixel to match the message bit.
        if (index < message_length * 8) {
          pixel = (pixel & ~1) | message_binary[index++];
        }

        // Write the modified pixel back to the image.
        fseek(image, -1, SEEK_CUR);
        fputc(pixel, image);
      }
    }
  }

  // Close the image file.
  fclose(image);

  printf("Message hidden successfully.\n");
}

// Reveal the secret message hidden inside an image.
void reveal_message(char *image_file) {
  // Open the image file.
  FILE *image = fopen(image_file, "rb");
  if (image == NULL) {
    printf("Error: could not open image file.\n");
    exit(1);
  }

  // Read the image header.
  byte header[54];
  fread(header, 54, 1, image);

  // Get the image dimensions.
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Read the message from the image.
  byte message_binary[width * height * 3 * 8];
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      for (int k = 0; k < 3; k++) {
        // Get the current pixel value.
        byte pixel = fgetc(image);

        // Extract the least significant bit of the pixel.
        message_binary[i * width * 3 * 8 + j * 3 * 8 + k * 8] = pixel & 1;
      }
    }
  }

  // Convert the message binary to ASCII text.
  char message[width * height * 3];
  for (int i = 0; i < width * height * 3; i++) {
    byte byte = 0;
    for (int j = 0; j < 8; j++) {
      byte |= message_binary[i * 8 + j] << j;
    }
    message[i] = byte;
  }

  // Print the message.
  printf("Message: %s\n", message);

  // Close the image file.
  fclose(image);
}

int main() {
  // Hide a message in an image.
  hide_message("image.bmp", "Hello, world!");

  // Reveal the message from the image.
  reveal_message("image.bmp");

  return 0;
}