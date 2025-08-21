//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define ESC "\033["
#define RESET ESC "0m"
#define BOLD ESC "1m"
#define REVERSE ESC "7m"

typedef struct {
  int width;
  int height;
  unsigned char *data;
} Image;

Image *load_image(char *filename) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    return NULL;
  }

  // Read the header
  unsigned char header[54];
  if (fread(header, 1, 54, file) != 54) {
    fclose(file);
    return NULL;
  }

  // Check if the file is a BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fclose(file);
    return NULL;
  }

  // Read the image dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Read the image data
  unsigned char *data = malloc(width * height * 3);
  if (!data) {
    fclose(file);
    return NULL;
  }

  if (fread(data, 1, width * height * 3, file) != width * height * 3) {
    free(data);
    fclose(file);
    return NULL;
  }

  fclose(file);

  // Create the Image struct
  Image *image = malloc(sizeof(Image));
  image->width = width;
  image->height = height;
  image->data = data;

  return image;
}

void free_image(Image *image) {
  free(image->data);
  free(image);
}

char *ascii_art(Image *image) {
  // Allocate memory for the ASCII art
  char *art = malloc(image->width * image->height * 2 + 1);
  if (!art) {
    return NULL;
  }

  // Convert the image to ASCII art
  int index = 0;
  for (int y = 0; y < image->height; y++) {
    for (int x = 0; x < image->width; x++) {
      // Get the RGB values for the pixel
      int r = image->data[index++];
      int g = image->data[index++];
      int b = image->data[index++];

      // Convert the RGB values to a grayscale value
      int gray = (r + g + b) / 3;

      // Choose an ASCII character based on the grayscale value
      char c;
      if (gray < 32) {
        c = '#';
      } else if (gray < 64) {
        c = '8';
      } else if (gray < 96) {
        c = '&';
      } else if (gray < 128) {
        c = '*';
      } else if (gray < 160) {
        c = 'o';
      } else if (gray < 192) {
        c = ' ';
      } else {
        c = '.';
      }

      // Add the ASCII character to the art
      art[index++] = c;
    }

    // Add a newline character to the art
    art[index++] = '\n';
  }

  // Add a null terminator to the art
  art[index] = '\0';

  return art;
}

void print_art(char *art) {
  // Print the ASCII art to the console
  printf("%s", art);
}

int main(int argc, char **argv) {
  // Check if a filename was provided
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Load the image
  Image *image = load_image(argv[1]);
  if (!image) {
    printf("Error: Could not load image %s\n", argv[1]);
    return 1;
  }

  // Convert the image to ASCII art
  char *art = ascii_art(image);
  if (!art) {
    printf("Error: Could not convert image to ASCII art\n");
    free_image(image);
    return 1;
  }

  // Print the ASCII art to the console
  print_art(art);

  // Free the memory allocated for the image and the ASCII art
  free_image(image);
  free(art);

  return 0;
}