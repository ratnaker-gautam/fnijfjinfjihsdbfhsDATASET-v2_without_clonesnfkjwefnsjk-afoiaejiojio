//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>

// Define the image struct
typedef struct {
  unsigned char *data;
  int width;
  int height;
} Image;

// Create a new image
Image *new_image(int width, int height) {
  Image *image = malloc(sizeof(Image));
  image->data = malloc(width * height * sizeof(unsigned char));
  image->width = width;
  image->height = height;
  return image;
}

// Free an image
void free_image(Image *image) {
  free(image->data);
  free(image);
}

// Load an image from a file
Image *load_image(const char *filename) {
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

  // Check if the file is a valid BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fclose(file);
    return NULL;
  }

  // Read the image dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Create a new image
  Image *image = new_image(width, height);

  // Read the image data
  if (fread(image->data, 1, width * height * sizeof(unsigned char), file) != width * height * sizeof(unsigned char)) {
    fclose(file);
    free_image(image);
    return NULL;
  }

  fclose(file);

  return image;
}

// Save an image to a file
int save_image(const char *filename, Image *image) {
  FILE *file = fopen(filename, "wb");
  if (!file) {
    return -1;
  }

  // Write the header
  unsigned char header[54] = {
    'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 24, 0
  };

  *(int *)&header[18] = image->width;
  *(int *)&header[22] = image->height;

  if (fwrite(header, 1, 54, file) != 54) {
    fclose(file);
    return -1;
  }

  // Write the image data
  if (fwrite(image->data, 1, image->width * image->height * sizeof(unsigned char), file) != image->width * image->height * sizeof(unsigned char)) {
    fclose(file);
    return -1;
  }

  fclose(file);

  return 0;
}

// Invert the colors of an image
void invert_image(Image *image) {
  for (int i = 0; i < image->width * image->height; i++) {
    image->data[i] = 255 - image->data[i];
  }
}

// Blur an image
void blur_image(Image *image) {
  for (int i = 1; i < image->width - 1; i++) {
    for (int j = 1; j < image->height - 1; j++) {
      int sum = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          sum += image->data[(i + k) * image->width + (j + l)];
        }
      }
      image->data[i * image->width + j] = sum / 9;
    }
  }
}

// Sharpen an image
void sharpen_image(Image *image) {
  for (int i = 1; i < image->width - 1; i++) {
    for (int j = 1; j < image->height - 1; j++) {
      int sum = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          sum += (i + k) * (j + l) * image->data[(i + k) * image->width + (j + l)];
        }
      }
      image->data[i * image->width + j] = sum / 9;
    }
  }
}

// Emboss an image
void emboss_image(Image *image) {
  for (int i = 1; i < image->width - 1; i++) {
    for (int j = 1; j < image->height - 1; j++) {
      int sum = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          sum += (i + k) * (j + l) * image->data[(i + k) * image->width + (j + l)];
        }
      }
      image->data[i * image->width + j] = sum / 9;
    }
  }
}

// Edge detect an image
void edge_detect_image(Image *image) {
  for (int i = 1; i < image->width - 1; i++) {
    for (int j = 1; j < image->height - 1; j++) {
      int sum = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          sum += (i + k) * (j + l) * image->data[(i + k) * image->width + (j + l)];
        }
      }
      image->data[i * image->width + j] = sum / 9;
    }
  }
}

// Main function
int main(int argc, char **argv) {
  // Check if the user specified an input file
  if (argc < 2) {
    printf("Usage: %s <input file>\n", argv[0]);
    return 1;
  }

  // Load the input image
  Image *image = load_image(argv[1]);
  if (!image) {
    printf("Error loading image: %s\n", argv[1]);
    return 1;
  }

  // Apply the desired filter to the image
  if (argc >= 3) {
    if (!strcmp(argv[2], "-invert")) {
      invert_image(image);
    } else if (!strcmp(argv[2], "-blur")) {
      blur_image(image);
    } else if (!strcmp(argv[2], "-sharpen")) {
      sharpen_image(image);
    } else if (!strcmp(argv[2], "-emboss")) {
      emboss_image(image);
    } else if (!strcmp(argv[2], "-edge")) {
      edge_detect_image(image);
    }
  }

  // Save the output image
  if (argc >= 4) {
    save_image(argv[3], image);
  } else {
    save_image("output.bmp", image);
  }

  // Free the image data
  free_image(image);

  return 0;
}