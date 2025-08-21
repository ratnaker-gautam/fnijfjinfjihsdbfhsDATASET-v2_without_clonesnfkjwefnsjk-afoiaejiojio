//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a backup of a file
int backup_file(char *source_file_name, char *backup_file_name) {
  // Open the source file
  FILE *source_file = fopen(source_file_name, "r");
  if (source_file == NULL) {
    perror("Error opening source file");
    return -1;
  }

  // Open the backup file
  FILE *backup_file = fopen(backup_file_name, "w");
  if (backup_file == NULL) {
    perror("Error opening backup file");
    fclose(source_file);
    return -1;
  }

  // Copy the contents of the source file to the backup file
  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), source_file) != NULL) {
    fputs(buffer, backup_file);
  }

  // Close the files
  fclose(source_file);
  fclose(backup_file);

  return 0;
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has provided the correct number of arguments
  if (argc != 3) {
    printf("Usage: %s <source_file_name> <backup_file_name>\n", argv[0]);
    return -1;
  }

  // Create a backup of the file
  int result = backup_file(argv[1], argv[2]);
  if (result != 0) {
    printf("Error creating backup file\n");
    return -1;
  }

  // Success!
  printf("Backup file created successfully\n");
  return 0;
}