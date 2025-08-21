//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Define the metadata structure.
typedef struct {
  char *title;
  char *artist;
  char *album;
  char *year;
  char *genre;
} metadata_t;

// Read the metadata from a file.
int read_metadata(const char *filename, metadata_t *metadata) {
  // Open the file.
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return -1;
  }

  // Read the ID3v2 header.
  uint8_t header[10];
  if (fread(header, 1, 10, fp) != 10) {
    fclose(fp);
    return -1;
  }

  // Check the ID3v2 header.
  if (memcmp(header, "ID3", 3) != 0) {
    fclose(fp);
    return -1;
  }

  // Read the ID3v2 version.
  uint8_t version = header[3];

  // Read the ID3v2 flags.
  uint8_t flags = header[5];

  // Read the ID3v2 size.
  uint32_t size = (header[6] << 21) | (header[7] << 14) | (header[8] << 7) | header[9];

  // Read the ID3v2 frames.
  while (size > 0) {
    // Read the frame header.
    uint8_t frame_header[10];
    if (fread(frame_header, 1, 10, fp) != 10) {
      fclose(fp);
      return -1;
    }

    // Check the frame header.
    if (memcmp(frame_header, "T", 1) != 0) {
      size -= 10;
      continue;
    }

    // Read the frame size.
    uint32_t frame_size = (frame_header[4] << 24) | (frame_header[5] << 16) | (frame_header[6] << 8) | frame_header[7];

    // Read the frame data.
    char *frame_data = malloc(frame_size);
    if (frame_data == NULL) {
      fclose(fp);
      return -1;
    }
    if (fread(frame_data, 1, frame_size, fp) != frame_size) {
      free(frame_data);
      fclose(fp);
      return -1;
    }

    // Process the frame data.
    switch (frame_header[3]) {
      case 0x00:  // Title
        metadata->title = strdup(frame_data);
        break;
      case 0x01:  // Artist
        metadata->artist = strdup(frame_data);
        break;
      case 0x03:  // Album
        metadata->album = strdup(frame_data);
        break;
      case 0x09:  // Year
        metadata->year = strdup(frame_data);
        break;
      case 0x0C:  // Genre
        metadata->genre = strdup(frame_data);
        break;
    }

    // Free the frame data.
    free(frame_data);

    // Update the size.
    size -= 10 + frame_size;
  }

  // Close the file.
  fclose(fp);

  // Return 0 on success.
  return 0;
}

// Print the metadata.
void print_metadata(const metadata_t *metadata) {
  printf("Title: %s\n", metadata->title);
  printf("Artist: %s\n", metadata->artist);
  printf("Album: %s\n", metadata->album);
  printf("Year: %s\n", metadata->year);
  printf("Genre: %s\n", metadata->genre);
}

// Free the metadata.
void free_metadata(metadata_t *metadata) {
  free(metadata->title);
  free(metadata->artist);
  free(metadata->album);
  free(metadata->year);
  free(metadata->genre);
}

// Main function.
int main(int argc, char **argv) {
  // Check the number of arguments.
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Read the metadata from the file.
  metadata_t metadata;
  int result = read_metadata(argv[1], &metadata);
  if (result != 0) {
    fprintf(stderr, "Error reading metadata from file: %s\n", argv[1]);
    return 1;
  }

  // Print the metadata.
  print_metadata(&metadata);

  // Free the metadata.
  free_metadata(&metadata);

  // Return 0 on success.
  return 0;
}