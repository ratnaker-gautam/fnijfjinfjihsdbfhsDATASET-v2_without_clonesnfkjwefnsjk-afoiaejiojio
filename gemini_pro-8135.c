//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the metadata structure.
typedef struct {
  char *title;
  char *author;
  char *date;
} Metadata;

// Define the function to extract metadata from a file.
Metadata *extract_metadata(const char *filename) {
  // Open the file.
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  // Allocate memory for the metadata structure.
  Metadata *metadata = malloc(sizeof(Metadata));
  if (metadata == NULL) {
    fclose(fp);
    return NULL;
  }

  // Initialize the metadata structure.
  metadata->title = NULL;
  metadata->author = NULL;
  metadata->date = NULL;

  // Read the file line by line.
  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Check if the line contains the title.
    if (strncmp(line, "Title: ", 7) == 0) {
      // Allocate memory for the title.
      metadata->title = malloc(strlen(line) - 7 + 1);
      if (metadata->title == NULL) {
        fclose(fp);
        free(metadata);
        return NULL;
      }

      // Copy the title to the metadata structure.
      strcpy(metadata->title, line + 7);
    }

    // Check if the line contains the author.
    else if (strncmp(line, "Author: ", 8) == 0) {
      // Allocate memory for the author.
      metadata->author = malloc(strlen(line) - 8 + 1);
      if (metadata->author == NULL) {
        fclose(fp);
        free(metadata->title);
        free(metadata);
        return NULL;
      }

      // Copy the author to the metadata structure.
      strcpy(metadata->author, line + 8);
    }

    // Check if the line contains the date.
    else if (strncmp(line, "Date: ", 6) == 0) {
      // Allocate memory for the date.
      metadata->date = malloc(strlen(line) - 6 + 1);
      if (metadata->date == NULL) {
        fclose(fp);
        free(metadata->title);
        free(metadata->author);
        free(metadata);
        return NULL;
      }

      // Copy the date to the metadata structure.
      strcpy(metadata->date, line + 6);
    }
  }

  // Close the file.
  fclose(fp);

  // Return the metadata structure.
  return metadata;
}

// Define the function to free the memory allocated for the metadata structure.
void free_metadata(Metadata *metadata) {
  // Free the memory allocated for the title.
  free(metadata->title);

  // Free the memory allocated for the author.
  free(metadata->author);

  // Free the memory allocated for the date.
  free(metadata->date);

  // Free the memory allocated for the metadata structure.
  free(metadata);
}

// Define the main function.
int main(int argc, char *argv[]) {
  // Check if the user specified a filename.
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Extract the metadata from the file.
  Metadata *metadata = extract_metadata(argv[1]);
  if (metadata == NULL) {
    printf("Error: Could not extract metadata from file.\n");
    return 1;
  }

  // Print the metadata.
  printf("Title: %s\n", metadata->title);
  printf("Author: %s\n", metadata->author);
  printf("Date: %s\n", metadata->date);

  // Free the memory allocated for the metadata structure.
  free_metadata(metadata);

  return 0;
}