//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024 * 1024

// The main function.
int main(int argc, char *argv[]) {
  // Check if the user has provided a file name.
  if (argc < 2) {
    printf("Usage: %s <file name>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file.
  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    printf("Could not open file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Get the file size.
  fseek(file, 0, SEEK_END);
  long file_size = ftell(file);
  fseek(file, 0, SEEK_SET);

  // Read the file into memory.
  char *file_content = malloc(file_size);
  if (file_content == NULL) {
    printf("Could not allocate memory for file content.\n");
    fclose(file);
    return EXIT_FAILURE;
  }
  fread(file_content, 1, file_size, file);

  // Scan the file for viruses.
  int virus_found = 0;
  for (long i = 0; i < file_size; i++) {
    // Check if the current byte is a virus.
    if (file_content[i] == 'V') {
      virus_found = 1;
      break;
    }
  }

  // Print the results of the scan.
  if (virus_found) {
    printf("Virus found in file: %s\n", argv[1]);
  } else {
    printf("No virus found in file: %s\n", argv[1]);
  }

  // Free the memory allocated for the file content.
  free(file_content);

  // Close the file.
  fclose(file);

  return EXIT_SUCCESS;
}