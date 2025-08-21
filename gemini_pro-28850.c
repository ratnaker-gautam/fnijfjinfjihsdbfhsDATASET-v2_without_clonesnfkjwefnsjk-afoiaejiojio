//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Extracting metadata from a file
int main(int argc, char *argv[]) {
  // Check if a filename is provided
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file for metadata extraction
  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror(argv[1]);
    return EXIT_FAILURE;
  }

  // Reading file header
  char header[1024];
  size_t header_size = fread(header, sizeof(char), sizeof(header), fp);
  if (header_size < sizeof(header)) {
    fprintf(stderr, "Error reading file header\n");
    fclose(fp);
    return EXIT_FAILURE;
  }

  // Detecting file type based on header
  char *signature = strstr(header, "JFIF");
  if (signature != NULL) {
    printf("File type: JPEG\n");
  } else if (strstr(header, "GIF8") != NULL) {
    printf("File type: GIF\n");
  } else if (strstr(header, "PNG") != NULL) {
    printf("File type: PNG\n");
  } else {
    printf("File type: Unknown\n");
  }

  // Extracting resolution from metadata
  int width, height;
  if (signature != NULL) {
    char *width_ptr = strstr(header, "width=");
    if (width_ptr != NULL) {
      width = atoi(width_ptr + 6);
    }

    char *height_ptr = strstr(header, "height=");
    if (height_ptr != NULL) {
      height = atoi(height_ptr + 7);
    }
  }

  printf("Resolution: %dx%d\n", width, height);

  // Closing the file
  fclose(fp);

  return EXIT_SUCCESS;
}