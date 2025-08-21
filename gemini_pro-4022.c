//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a log line.
#define MAX_LOG_LINE_LENGTH 1024

// Define the maximum number of log lines to store in memory.
#define MAX_LOG_LINES 1000

// Define the structure of a log line.
typedef struct LogLine {
  char *line;
  int line_number;
} LogLine;

// Define the structure of a log file.
typedef struct LogFile {
  FILE *file;
  LogLine *lines;
  int num_lines;
} LogFile;

// Create a new log file.
LogFile *log_file_new(const char *filename) {
  LogFile *log_file = malloc(sizeof(LogFile));
  if (log_file == NULL) {
    return NULL;
  }

  log_file->file = fopen(filename, "r");
  if (log_file->file == NULL) {
    free(log_file);
    return NULL;
  }

  log_file->lines = NULL;
  log_file->num_lines = 0;

  return log_file;
}

// Free a log file.
void log_file_free(LogFile *log_file) {
  if (log_file == NULL) {
    return;
  }

  if (log_file->file != NULL) {
    fclose(log_file->file);
  }

  if (log_file->lines != NULL) {
    for (int i = 0; i < log_file->num_lines; i++) {
      free(log_file->lines[i].line);
    }
    free(log_file->lines);
  }

  free(log_file);
}

// Read a line from a log file.
char *log_file_readline(LogFile *log_file) {
  if (log_file == NULL || log_file->file == NULL) {
    return NULL;
  }

  char *line = NULL;
  size_t len = 0;
  ssize_t nread = getline(&line, &len, log_file->file);
  if (nread == -1) {
    free(line);
    return NULL;
  }

  return line;
}

// Parse a log line.
LogLine log_line_parse(const char *line) {
  LogLine log_line;

  log_line.line = strdup(line);
  log_line.line_number = 0;

  return log_line;
}

// Add a log line to a log file.
void log_file_add_line(LogFile *log_file, LogLine log_line) {
  if (log_file == NULL) {
    return;
  }

  if (log_file->num_lines == MAX_LOG_LINES) {
    return;
  }

  log_file->lines[log_file->num_lines++] = log_line;
}

// Print a log line.
void log_line_print(LogLine log_line) {
  printf("%d: %s", log_line.line_number, log_line.line);
}

// Print a log file.
void log_file_print(LogFile *log_file) {
  if (log_file == NULL) {
    return;
  }

  for (int i = 0; i < log_file->num_lines; i++) {
    log_line_print(log_file->lines[i]);
  }
}

int main() {
  // Create a new log file.
  LogFile *log_file = log_file_new("log.txt");
  if (log_file == NULL) {
    fprintf(stderr, "Error: could not open log file.\n");
    return EXIT_FAILURE;
  }

  // Read the log file line by line.
  char *line;
  while ((line = log_file_readline(log_file)) != NULL) {
    // Parse the log line.
    LogLine log_line = log_line_parse(line);

    // Add the log line to the log file.
    log_file_add_line(log_file, log_line);

    // Free the log line.
    free(line);
  }

  // Print the log file.
  log_file_print(log_file);

  // Free the log file.
  log_file_free(log_file);

  return EXIT_SUCCESS;
}