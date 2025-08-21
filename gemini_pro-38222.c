//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of files to backup
#define MAX_FILES 100

// Define the maximum size of each file
#define MAX_FILE_SIZE 1024

// Define the date format
#define DATE_FORMAT "%Y-%m-%d"

// Define the time format
#define TIME_FORMAT "%H:%M:%S"

// Define the backup file name format
#define BACKUP_FILE_NAME_FORMAT "backup-%s-%s.txt"

// Function to get the current date
char *get_current_date() {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  char *date = malloc(sizeof(char) * 20);
  strftime(date, 20, DATE_FORMAT, tm);
  return date;
}

// Function to get the current time
char *get_current_time() {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  char *time = malloc(sizeof(char) * 20);
  strftime(time, 20, TIME_FORMAT, tm);
  return time;
}

// Function to create a backup file name
char *create_backup_file_name(char *date, char *time, char *file_name) {
  char *backup_file_name = malloc(sizeof(char) * (strlen(BACKUP_FILE_NAME_FORMAT) + strlen(date) + strlen(time) + strlen(file_name)));
  sprintf(backup_file_name, BACKUP_FILE_NAME_FORMAT, date, time, file_name);
  return backup_file_name;
}

// Function to backup a file
int backup_file(char *file_name) {
  // Open the file to be backed up
  FILE *file = fopen(file_name, "r");
  if (file == NULL) {
    return -1;
  }

  // Get the current date and time
  char *date = get_current_date();
  char *time = get_current_time();

  // Create the backup file name
  char *backup_file_name = create_backup_file_name(date, time, file_name);

  // Open the backup file
  FILE *backup_file = fopen(backup_file_name, "w");
  if (backup_file == NULL) {
    return -1;
  }

  // Copy the contents of the file to the backup file
  char buffer[MAX_FILE_SIZE];
  while (fgets(buffer, MAX_FILE_SIZE, file) != NULL) {
    fputs(buffer, backup_file);
  }

  // Close the files
  fclose(file);
  fclose(backup_file);

  // Free the memory allocated for the date, time, and backup file name
  free(date);
  free(time);
  free(backup_file_name);

  return 0;
}

// Function to backup multiple files
int backup_files(char **file_names, int num_files) {
  for (int i = 0; i < num_files; i++) {
    if (backup_file(file_names[i]) != 0) {
      return -1;
    }
  }

  return 0;
}

// Main function
int main() {
  // Define the array of file names to be backed up
  char *file_names[] = {"file1.txt", "file2.txt", "file3.txt"};

  // Define the number of files to be backed up
  int num_files = sizeof(file_names) / sizeof(char *);

  // Backup the files
  if (backup_files(file_names, num_files) != 0) {
    return -1;
  }

  return 0;
}