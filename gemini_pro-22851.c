//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the buffer
#define MAX_BUFFER_SIZE 1024

// Define the signature of the virus
#define VIRUS_SIGNATURE "I am a virus"

// Function to scan a file for the virus
int scan_file(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    printf("Error opening file %s\n", filename);
    return -1;
  }

  // Read the file into a buffer
  char buffer[MAX_BUFFER_SIZE];
  size_t bytes_read = fread(buffer, 1, MAX_BUFFER_SIZE, file);
  if (bytes_read == 0) {
    printf("Error reading file %s\n", filename);
    fclose(file);
    return -1;
  }

  // Search for the virus signature in the buffer
  char *signature_found = strstr(buffer, VIRUS_SIGNATURE);
  if (signature_found != NULL) {
    printf("Virus found in file %s at offset %ld\n", filename, signature_found - buffer);
    fclose(file);
    return 1;
  }

  // No virus found
  fclose(file);
  return 0;
}

// Main function
int main(int argc, char *argv[]) {
  // Check if a filename was specified
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  // Scan the file for the virus
  int result = scan_file(argv[1]);

  // Print the result
  if (result == 1) {
    printf("Virus detected!\n");
  } else if (result == 0) {
    printf("No virus detected.\n");
  } else {
    printf("Error scanning file.\n");
  }

  return 0;
}