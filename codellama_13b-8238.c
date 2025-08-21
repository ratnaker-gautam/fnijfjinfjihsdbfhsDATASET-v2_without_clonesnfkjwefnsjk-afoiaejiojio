//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: all-encompassing
/*
 * File Backup System
 *
 * This program creates a backup of a given file.
 *
 * Usage: ./file_backup [file_path] [backup_path]
 *
 * Example: ./file_backup /path/to/file.txt /path/to/backup/file.txt
 *
 * The program will create a backup of the original file and save it to the
 * specified backup path.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  // Check if the number of arguments is correct
  if (argc != 3) {
    printf("Usage: ./file_backup [file_path] [backup_path]\n");
    return 1;
  }

  // Get the file path and backup path from the arguments
  char *file_path = argv[1];
  char *backup_path = argv[2];

  // Open the file for reading
  FILE *file = fopen(file_path, "r");
  if (file == NULL) {
    printf("Error: Unable to open file for reading.\n");
    return 1;
  }

  // Open the backup file for writing
  FILE *backup = fopen(backup_path, "w");
  if (backup == NULL) {
    printf("Error: Unable to open backup file for writing.\n");
    fclose(file);
    return 1;
  }

  // Copy the contents of the file to the backup file
  char buffer[BUFFER_SIZE];
  while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
    fputs(buffer, backup);
  }

  // Close the files
  fclose(file);
  fclose(backup);

  printf("Backup created successfully.\n");
  return 0;
}