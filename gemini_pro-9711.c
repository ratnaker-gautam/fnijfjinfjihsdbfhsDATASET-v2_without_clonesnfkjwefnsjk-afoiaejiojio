//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Define Romeo and Juliet as structures
typedef struct {
  char *name;
  int age;
  char *occupation;
} Romeo;

typedef struct {
  char *name;
  int age;
  char *family;
} Juliet;

// Define a function to extract metadata from Romeo
int extract_romeo_metadata(Romeo *romeo, char *buf, size_t buf_size) {
  // Check if the input parameters are valid
  if (romeo == NULL || buf == NULL || buf_size <= 0) {
    return -1;
  }

  // Clear the buffer
  memset(buf, 0, buf_size);

  // Extract metadata from Romeo
  snprintf(buf, buf_size, "Name: %s\nAge: %d\nOccupation: %s\n", romeo->name, romeo->age, romeo->occupation);

  // Return the number of bytes written to the buffer
  return strlen(buf);
}

// Define a function to extract metadata from Juliet
int extract_juliet_metadata(Juliet *juliet, char *buf, size_t buf_size) {
  // Check if the input parameters are valid
  if (juliet == NULL || buf == NULL || buf_size <= 0) {
    return -1;
  }

  // Clear the buffer
  memset(buf, 0, buf_size);

  // Extract metadata from Juliet
  snprintf(buf, buf_size, "Name: %s\nAge: %d\nFamily: %s\n", juliet->name, juliet->age, juliet->family);

  // Return the number of bytes written to the buffer
  return strlen(buf);
}

// Create Romeo and Juliet instances
Romeo romeo = {
  .name = "Romeo Montague",
  .age = 16,
  .occupation = "Student"
};

Juliet juliet = {
  .name = "Juliet Capulet",
  .age = 13,
  .family = "Capulet"
};

int main() {
  // Allocate buffers to store the metadata
  char romeo_metadata[1024];
  char juliet_metadata[1024];

  // Extract metadata from Romeo and Juliet
  int romeo_metadata_size = extract_romeo_metadata(&romeo, romeo_metadata, sizeof(romeo_metadata));
  int juliet_metadata_size = extract_juliet_metadata(&juliet, juliet_metadata, sizeof(juliet_metadata));

  // Check if metadata extraction was successful
  if (romeo_metadata_size < 0 || juliet_metadata_size < 0) {
    fprintf(stderr, "Error extracting metadata\n");
    return 1;
  }

  // Print extracted metadata
  printf("Romeo's metadata:\n%s\n", romeo_metadata);
  printf("Juliet's metadata:\n%s\n", juliet_metadata);

  return 0;
}