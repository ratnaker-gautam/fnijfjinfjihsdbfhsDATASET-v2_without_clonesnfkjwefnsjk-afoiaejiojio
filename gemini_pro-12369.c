//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Image structure
typedef struct {
  int width;
  int height;
  unsigned char *data;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file '%s'\n", filename);
    return NULL;
  }

  // Read the header
  unsigned char header[18];
  if (fread(header, 1, 18, fp) != 18) {
    fprintf(stderr, "Error: could not read header from file '%s'\n", filename);
    fclose(fp);
    return NULL;
  }

  // Check the header
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: file '%s' is not a valid BMP file\n", filename);
    fclose(fp);
    return NULL;
  }

  // Get the image dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Allocate memory for the image data
  unsigned char *data = (unsigned char *)malloc(width * height * 3);
  if (data == NULL) {
    fprintf(stderr, "Error: could not allocate memory for image data\n");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
    fprintf(stderr, "Error: could not read image data from file '%s'\n", filename);
    fclose(fp);
    free(data);
    return NULL;
  }

  fclose(fp);

  // Create the image struct
  Image *image = (Image *)malloc(sizeof(Image));
  if (image == NULL) {
    fprintf(stderr, "Error: could not allocate memory for image struct\n");
    free(data);
    return NULL;
  }

  image->width = width;
  image->height = height;
  image->data = data;

  return image;
}

// Free an image
void free_image(Image *image) {
  if (image != NULL) {
    if (image->data != NULL) {
      free(image->data);
    }
    free(image);
  }
}

// Convert an image to ASCII art
char *image_to_ascii(const Image *image) {
  // Allocate memory for the ASCII art
  char *ascii = (char *)malloc(image->width * image->height + 1);
  if (ascii == NULL) {
    fprintf(stderr, "Error: could not allocate memory for ASCII art\n");
    return NULL;
  }

  // Convert the image to ASCII art
  int i, j;
  for (i = 0; i < image->height; i++) {
    for (j = 0; j < image->width; j++) {
      // Get the pixel value
      unsigned char pixel = image->data[i * image->width * 3 + j * 3];

      // Convert the pixel value to an ASCII character
      char character;
      if (pixel < 32) {
        character = '.';
      } else if (pixel < 64) {
        character = ',';
      } else if (pixel < 96) {
        character = 'o';
      } else if (pixel < 128) {
        character = 'O';
      } else if (pixel < 160) {
        character = 'X';
      } else if (pixel < 192) {
        character = '#';
      } else if (pixel < 224) {
        character = '$';
      } else {
        character = '@';
      }

      // Add the ASCII character to the ASCII art
      ascii[i * image->width + j] = character;
    }
  }

  // Add a null terminator to the ASCII art
  ascii[image->width * image->height] = '\0';

  return ascii;
}

// Free the ASCII art
void free_ascii(char *ascii) {
  if (ascii != NULL) {
    free(ascii);
  }
}

// Print the ASCII art to the console
void print_ascii(const char *ascii) {
  printf("%s\n", ascii);
}

// Main function
int main(int argc, char *argv[]) {
  // Check the number of arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Load the image
  Image *image = load_image(argv[1]);
  if (image == NULL) {
    return 1;
  }

  // Convert the image to ASCII art
  char *ascii = image_to_ascii(image);
  if (ascii == NULL) {
    free_image(image);
    return 1;
  }

  // Print the ASCII art to the console
  print_ascii(ascii);

  // Free the image and the ASCII art
  free_image(image);
  free_ascii(ascii);

  return 0;
}