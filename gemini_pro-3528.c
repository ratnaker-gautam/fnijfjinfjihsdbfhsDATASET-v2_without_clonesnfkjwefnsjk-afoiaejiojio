//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: decentralized
// Decentralized Image Editor

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

struct Node {
    struct Node *next;
    struct Image *image;
};

struct Image {
    int width;
    int height;
    unsigned char *pixels;
};

struct Node *head;

// Creates a new image
struct Image *new_image(int width, int height) {
  // Allocate memory for the image
  struct Image *image = malloc(sizeof(struct Image));
  if (image == NULL) {
    return NULL;
  }
  
  // Set the image's width and height
  image->width = width;
  image->height = height;
  
  // Allocate memory for the image's pixels
  image->pixels = malloc(width * height * sizeof(unsigned char));
  if (image->pixels == NULL) {
    free(image);
    return NULL;
  }
  
  // Initialize the image's pixels to black
  memset(image->pixels, 0, width * height * sizeof(unsigned char));
  
  return image;
}

// Frees the memory allocated for an image
void free_image(struct Image *image) {
  // Free the memory allocated for the image's pixels
  free(image->pixels);
  
  // Free the memory allocated for the image
  free(image);
}

// Adds an image to the linked list
void add_image(struct Image *image) {
  // Create a new node
  struct Node *node = malloc(sizeof(struct Node));
  if (node == NULL) {
    return;
  }
  
  // Set the node's image
  node->image = image;
  
  // Insert the node at the beginning of the linked list
  node->next = head;
  head = node;
}

// Applies a filter to an image
void apply_filter(struct Image *image, void (*filter)(unsigned char *pixels, int width, int height)) {
  // Apply the filter to the image's pixels
  filter(image->pixels, image->width, image->height);
}

// Inverts the colors of an image
void invert_colors(unsigned char *pixels, int width, int height) {
  for (int i = 0; i < width * height; i++) {
    pixels[i] = 255 - pixels[i];
  }
}

// Converts an image to grayscale
void grayscale(unsigned char *pixels, int width, int height) {
  for (int i = 0; i < width * height; i++) {
    unsigned char gray = (pixels[i] + pixels[i+1] + pixels[i+2]) / 3;
    pixels[i] = gray;
    pixels[i+1] = gray;
    pixels[i+2] = gray;
  }
}

// Blurs an image
void blur(unsigned char *pixels, int width, int height) {
  // Create a temporary buffer to store the blurred image
  unsigned char *blurred = malloc(width * height * sizeof(unsigned char));
  if (blurred == NULL) {
    return;
  }
  
  // Iterate over each pixel in the image
  for (int i = 0; i < width * height; i++) {
    // Get the average of the pixel and its neighbors
    int blur = 0;
    for (int j = -1; j <= 1; j++) {
      for (int k = -1; k <= 1; k++) {
        int x = i % width + j;
        int y = i / width + k;
        
        if (x >= 0 && x < width && y >= 0 && y < height) {
          blur += pixels[y * width + x];
        }
      }
    }
    
    blur /= 9;
    
    // Set the blurred pixel
    blurred[i] = blur;
  }
  
  // Copy the blurred image back to the original image
  memcpy(pixels, blurred, width * height * sizeof(unsigned char));
  
  // Free the memory allocated for the temporary buffer
  free(blurred);
}

// Sharpens an image
void sharpen(unsigned char *pixels, int width, int height) {
  // Create a temporary buffer to store the sharpened image
  unsigned char *sharpened = malloc(width * height * sizeof(unsigned char));
  if (sharpened == NULL) {
    return;
  }
  
  // Iterate over each pixel in the image
  for (int i = 0; i < width * height; i++) {
    // Get the difference between the pixel and its neighbors
    int sharp = 0;
    for (int j = -1; j <= 1; j++) {
      for (int k = -1; k <= 1; k++) {
        int x = i % width + j;
        int y = i / width + k;
        
        if (x >= 0 && x < width && y >= 0 && y < height) {
          sharp += pixels[y * width + x] - pixels[i];
        }
      }
    }
    
    // Set the sharpened pixel
    sharpened[i] = pixels[i] + sharp;
  }
  
  // Copy the sharpened image back to the original image
  memcpy(pixels, sharpened, width * height * sizeof(unsigned char));
  
  // Free the memory allocated for the temporary buffer
  free(sharpened);
}

// Embosses an image
void emboss(unsigned char *pixels, int width, int height) {
  // Create a temporary buffer to store the embossed image
  unsigned char *embossed = malloc(width * height * sizeof(unsigned char));
  if (embossed == NULL) {
    return;
  }
  
  // Iterate over each pixel in the image
  for (int i = 0; i < width * height; i++) {
    // Get the difference between the pixel and its neighbors
    int emboss = 0;
    for (int j = -1; j <= 1; j++) {
      for (int k = -1; k <= 1; k++) {
        int x = i % width + j;
        int y = i / width + k;
        
        if (x >= 0 && x < width && y >= 0 && y < height) {
          emboss += pixels[y * width + x] - pixels[i];
        }
      }
    }
    
    // Set the embossed pixel
    embossed[i] = pixels[i] + emboss;
  }
  
  // Copy the embossed image back to the original image
  memcpy(pixels, embossed, width * height * sizeof(unsigned char));
  
  // Free the memory allocated for the temporary buffer
  free(embossed);
}

// Outputs an image to a file
void output_image(struct Image *image, char *filename) {
  // Open the file
  FILE *file = fopen(filename, "wb");
  if (file == NULL) {
    return;
  }
  
  // Write the image's header to the file
  fprintf(file, "P5\n");
  fprintf(file, "%d %d\n", image->width, image->height);
  fprintf(file, "255\n");
  
  // Write the image's pixels to the file
  fwrite(image->pixels, 1, image->width * image->height, file);
  
  // Close the file
  fclose(file);
}

int main() {
  // Create a new image
  struct Image *image = new_image(MAX_WIDTH, MAX_HEIGHT);
  
  // Add the image to the linked list
  add_image(image);
  
  // Apply a filter to the image
  apply_filter(image, invert_colors);
  apply_filter(image, grayscale);
  apply_filter(image, blur);
  apply_filter(image, sharpen);
  apply_filter(image, emboss);
  
  // Output the image to a file
  output_image(image, "output.pbm");
  
  // Free the memory allocated for the image
  free_image(image);
  
  return 0;
}