//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file name
#define MAX_FILE_NAME_SIZE 256

// Define the maximum number of files to backup
#define MAX_NUM_FILES 10

// Define the file extension for backup files
#define BACKUP_FILE_EXTENSION ".bak"

// Get the current date and time
void get_date_time(char *date_time) {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  strftime(date_time, sizeof(date_time), "%Y-%m-%d %H:%M:%S", tm);
}

// Create a backup file
int create_backup_file(char *file_name) {
  // Get the current date and time
  char date_time[20];
  get_date_time(date_time);

  // Create the backup file name
  char backup_file_name[MAX_FILE_NAME_SIZE];
  strcpy(backup_file_name, file_name);
  strcat(backup_file_name, BACKUP_FILE_EXTENSION);

  // Open the original file
  FILE *original_file = fopen(file_name, "r");
  if (original_file == NULL) {
    printf("Error opening the original file %s\n", file_name);
    return -1;
  }

  // Open the backup file
  FILE *backup_file = fopen(backup_file_name, "w");
  if (backup_file == NULL) {
    printf("Error opening the backup file %s\n", backup_file_name);
    return -1;
  }

  // Copy the contents of the original file to the backup file
  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), original_file) != NULL) {
    fputs(buffer, backup_file);
  }

  // Close the original file
  fclose(original_file);

  // Close the backup file
  fclose(backup_file);

  // Print a success message
  printf("Backup file %s created successfully\n", backup_file_name);

  return 0;
}

// Backup a list of files
int backup_files(char **file_names, int num_files) {
  // Create backup files for each file
  for (int i = 0; i < num_files; i++) {
    if (create_backup_file(file_names[i]) != 0) {
      return -1;
    }
  }

  return 0;
}

// Get the list of files to backup
char **get_file_names(int *num_files) {
  // Allocate memory for the file names
  char **file_names = malloc(MAX_NUM_FILES * sizeof(char *));

  // Get the file names from the user
  printf("Enter the file names to backup (separated by spaces): ");
  char input[1024];
  fgets(input, sizeof(input), stdin);

  // Parse the file names from the input
  char *token = strtok(input, " ");
  int i = 0;
  while (token != NULL && i < MAX_NUM_FILES) {
    file_names[i] = malloc(strlen(token) + 1);
    strcpy(file_names[i], token);
    i++;
    token = strtok(NULL, " ");
  }

  // Set the number of files
  *num_files = i;

  return file_names;
}

// Clean up the file names
void cleanup_file_names(char **file_names, int num_files) {
  // Free the memory allocated for the file names
  for (int i = 0; i < num_files; i++) {
    free(file_names[i]);
  }

  // Free the memory allocated for the file names array
  free(file_names);
}

// Main function
int main() {
  // Get the list of files to backup
  int num_files;
  char **file_names = get_file_names(&num_files);

  // Backup the files
  if (backup_files(file_names, num_files) != 0) {
    printf("Error backing up the files\n");
    cleanup_file_names(file_names, num_files);
    return -1;
  }

  // Clean up the file names
  cleanup_file_names(file_names, num_files);

  return 0;
}