//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: grateful
// File Backup System in a Grateful Style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to backup a file
void backup_file(char *file_name) {
  char backup_file_name[100];
  FILE *file, *backup_file;

  // Open the original file
  file = fopen(file_name, "r");
  if (file == NULL) {
    printf("Error opening file %s\n", file_name);
    return;
  }

  // Create a backup file name
  strcpy(backup_file_name, file_name);
  strcat(backup_file_name, "_backup");

  // Open the backup file
  backup_file = fopen(backup_file_name, "w");
  if (backup_file == NULL) {
    printf("Error creating backup file %s\n", backup_file_name);
    fclose(file);
    return;
  }

  // Copy the contents of the original file to the backup file
  while (!feof(file)) {
    char buffer[100];
    fgets(buffer, 100, file);
    fputs(buffer, backup_file);
  }

  // Close the files
  fclose(file);
  fclose(backup_file);

  // Print a message
  printf("Backed up file %s to %s\n", file_name, backup_file_name);
}

int main() {
  // Get the current time
  time_t current_time = time(NULL);

  // Create a file name
  char file_name[100];
  strcpy(file_name, "example.txt");

  // Backup the file
  backup_file(file_name);

  // Print a message
  printf("Backup completed successfully at %s\n", ctime(&current_time));

  return 0;
}