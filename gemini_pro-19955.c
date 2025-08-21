//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>

// Constants
#define MAX_LOG_FILES 10
#define MAX_LOG_FILE_SIZE 1024 * 1024 * 10 // 10MB
#define MAX_LOG_LINE_SIZE 1024

// Thanks to the FreeBSD project for this function.
int getdirsize(const char *path) {
  struct stat st;
  DIR *dir;
  struct dirent *dent;
  int size = 0;

  if (stat(path, &st) == -1)
    return -1;
  if (!S_ISDIR(st.st_mode))
    return st.st_size;
  if ((dir = opendir(path)) == NULL)
    return -1;
  while ((dent = readdir(dir)) != NULL) {
    if (strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
      continue;
    size += getdirsize(path);
  }
  closedir(dir);
  return size;
}

int main(int argc, char **argv) {
  // Check for arguments
  if (argc != 2) {
    printf("Usage: %s <log directory>\n", argv[0]);
    return 1;
  }

  // Get the log directory
  char *log_dir = argv[1];

  // Get the number of log files
  DIR *dir;
  struct dirent *dent;
  int num_log_files = 0;
  if ((dir = opendir(log_dir)) == NULL) {
    printf("Error opening log directory: %s\n", log_dir);
    return 1;
  }
  while ((dent = readdir(dir)) != NULL) {
    if (strncmp(dent->d_name, "log.", 4) == 0)
      num_log_files++;
  }
  closedir(dir);

  // Check if the number of log files is too large
  if (num_log_files > MAX_LOG_FILES) {
    printf("Too many log files in directory: %s\n", log_dir);
    return 1;
  }

  // Get the total size of the log files
  int total_log_size = 0;
  if ((total_log_size = getdirsize(log_dir)) == -1) {
    printf("Error getting log file size: %s\n", log_dir);
    return 1;
  }

  // Check if the total log size is too large
  if (total_log_size > MAX_LOG_FILE_SIZE) {
    printf("Log files are too large: %s\n", log_dir);
    return 1;
  }

  // Open the log files and read the lines
  FILE **log_files = malloc(sizeof(FILE *) * num_log_files);
  char **log_lines = malloc(sizeof(char *) * num_log_files);
  int *log_line_counts = malloc(sizeof(int) * num_log_files);

  for (int i = 0; i < num_log_files; i++) {
    char log_file_name[100];
    sprintf(log_file_name, "%s/log.%d", log_dir, i);
    log_files[i] = fopen(log_file_name, "r");

    if (log_files[i] == NULL) {
      printf("Error opening log file: %s\n", log_file_name);
      return 1;
    }

    log_line_counts[i] = 0;
    log_lines[i] = malloc(sizeof(char) * MAX_LOG_FILE_SIZE);

    while (fgets(log_lines[i], MAX_LOG_FILE_SIZE, log_files[i]) != NULL) {
      log_line_counts[i]++;
    }
  }

  // Close the log files
  for (int i = 0; i < num_log_files; i++) {
    fclose(log_files[i]);
  }

  // Print the log file statistics
  printf("Log file statistics for directory: %s\n", log_dir);
  printf("--------------------------------------------------\n");
  
  printf("Total number of log files: %d\n", num_log_files);
  printf("Total size of log files: %d bytes\n\n", total_log_size);
  
  for (int i = 0; i < num_log_files; i++) {
    char log_file_name[100];
    sprintf(log_file_name, "log.%d", i);
    printf("Log file: %s\n", log_file_name);
    printf("Number of lines: %d\n", log_line_counts[i]);
    printf("Sample line: %s\n\n", log_lines[i]);
  }

  // Free the allocated memory
  for (int i = 0; i < num_log_files; i++) {
    free(log_lines[i]);
  }
  free(log_lines);
  free(log_line_counts);
  free(log_files);

  return 0;
}