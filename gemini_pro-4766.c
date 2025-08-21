//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the file header structure
typedef struct {
  unsigned char signature[4];  // File signature
  unsigned int version;        // File version
  unsigned int num_files;      // Number of files in the archive
} file_header_t;

// Define the file entry structure
typedef struct {
  unsigned int offset;         // Offset of the file data in the archive
  unsigned int size;           // Size of the file data in the archive
  char name[256];             // Name of the file
} file_entry_t;

// Main function
int main(int argc, char *argv[]) {
  // Check if the user provided a file name
  if (argc < 2) {
    printf("Usage: %s <archive_file>\n", argv[0]);
    return -1;
  }

  // Open the archive file
  FILE *archive = fopen(argv[1], "rb");
  if (archive == NULL) {
    printf("Error: Could not open the archive file.\n");
    return -1;
  }

  // Read the file header
  file_header_t header;
  fread(&header, sizeof(file_header_t), 1, archive);

  // Check the file signature
  if (memcmp(header.signature, "AR00", 4) != 0) {
    printf("Error: Invalid file signature.\n");
    fclose(archive);
    return -1;
  }

  // Print the file header information
  printf("File signature: %.*s\n", 4, header.signature);
  printf("Version: %u\n", header.version);
  printf("Number of files: %u\n", header.num_files);

  // Read the file entries
  file_entry_t entries[header.num_files];
  fread(entries, sizeof(file_entry_t), header.num_files, archive);

  // Print the file entry information
  for (unsigned int i = 0; i < header.num_files; i++) {
    printf("File %u:\n", i + 1);
    printf("  Offset: %u\n", entries[i].offset);
    printf("  Size: %u\n", entries[i].size);
    printf("  Name: %s\n", entries[i].name);
  }

  // Close the archive file
  fclose(archive);

  return 0;
}