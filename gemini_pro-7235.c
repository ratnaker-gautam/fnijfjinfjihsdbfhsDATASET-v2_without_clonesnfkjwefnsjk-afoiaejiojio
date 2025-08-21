//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a log line
#define MAX_LOG_LINE_LENGTH 1024

// Define the maximum number of log lines to store
#define MAX_LOG_LINES 1000

// Define the structure of a log line
typedef struct log_line {
  char *line;
  int line_number;
} log_line;

// Define the structure of a log file
typedef struct log_file {
  char *filename;
  FILE *file;
  log_line *lines;
  int num_lines;
} log_file;

// Create a new log file
log_file *create_log_file(char *filename) {
  // Allocate memory for the log file
  log_file *log_file = malloc(sizeof(log_file));
  if (log_file == NULL) {
    return NULL;
  }

  // Open the log file
  log_file->filename = strdup(filename);
  log_file->file = fopen(filename, "r");
  if (log_file->file == NULL) {
    free(log_file);
    return NULL;
  }

  // Initialize the log file's lines array
  log_file->lines = malloc(sizeof(log_line) * MAX_LOG_LINES);
  if (log_file->lines == NULL) {
    fclose(log_file->file);
    free(log_file);
    return NULL;
  }

  // Initialize the log file's num_lines field
  log_file->num_lines = 0;

  // Return the log file
  return log_file;
}

// Free the memory allocated for a log file
void free_log_file(log_file *log_file) {
  // Free the log file's lines array
  free(log_file->lines);

  // Close the log file
  fclose(log_file->file);

  // Free the log file
  free(log_file);
}

// Read the lines from a log file
int read_log_file(log_file *log_file) {
  // Read the log file line by line
  char line[MAX_LOG_LINE_LENGTH];
  while (fgets(line, MAX_LOG_LINE_LENGTH, log_file->file) != NULL) {
    // Allocate memory for the log line
    log_line *log_line = malloc(sizeof(log_line));
    if (log_line == NULL) {
      return -1;
    }

    // Copy the log line into the log line structure
    log_line->line = strdup(line);
    log_line->line_number = log_file->num_lines + 1;

    // Add the log line to the log file's lines array
    log_file->lines[log_file->num_lines] = *log_line;

    // Increment the log file's num_lines field
    log_file->num_lines++;
  }

  // Return 0 if successful
  return 0;
}

// Print the lines from a log file
void print_log_file(log_file *log_file) {
  // Print the log file's lines
  for (int i = 0; i < log_file->num_lines; i++) {
    printf("%d: %s", log_file->lines[i].line_number, log_file->lines[i].line);
  }
}

// Search for a pattern in a log file
int search_log_file(log_file *log_file, char *pattern) {
  // Search the log file's lines for the pattern
  for (int i = 0; i < log_file->num_lines; i++) {
    if (strstr(log_file->lines[i].line, pattern) != NULL) {
      // Print the matching log line
      printf("%d: %s", log_file->lines[i].line_number, log_file->lines[i].line);
    }
  }

  // Return 0 if successful
  return 0;
}

// Main function
int main() {
  // Create a log file
  log_file *log_file = create_log_file("log.txt");
  if (log_file == NULL) {
    perror("Error creating log file");
    return EXIT_FAILURE;
  }

  // Read the lines from the log file
  if (read_log_file(log_file) != 0) {
    perror("Error reading log file");
    free_log_file(log_file);
    return EXIT_FAILURE;
  }

  // Print the lines from the log file
  print_log_file(log_file);

  // Search for a pattern in the log file
  search_log_file(log_file, "ERROR");

  // Free the memory allocated for the log file
  free_log_file(log_file);

  // Return 0 if successful
  return EXIT_SUCCESS;
}