//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a log line
#define MAX_LOG_LINE_LENGTH 1024

// Define the maximum number of log lines to store in memory
#define MAX_LOG_LINES 1000

// Define the structure of a log line
typedef struct {
  char *line;
  int length;
} LogLine;

// Define the structure of a log file
typedef struct {
  FILE *file;
  LogLine *lines;
  int num_lines;
} LogFile;

// Create a new log file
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

  log_file->lines = malloc(sizeof(LogLine) * MAX_LOG_LINES);
  if (log_file->lines == NULL) {
    fclose(log_file->file);
    free(log_file);
    return NULL;
  }

  log_file->num_lines = 0;

  return log_file;
}

// Free a log file
void log_file_free(LogFile *log_file) {
  if (log_file == NULL) {
    return;
  }

  if (log_file->file != NULL) {
    fclose(log_file->file);
  }

  if (log_file->lines != NULL) {
    free(log_file->lines);
  }

  free(log_file);
}

// Read a log line from a log file
LogLine *log_file_read_line(LogFile *log_file) {
  if (log_file == NULL) {
    return NULL;
  }

  char line[MAX_LOG_LINE_LENGTH];
  if (fgets(line, MAX_LOG_LINE_LENGTH, log_file->file) == NULL) {
    return NULL;
  }

  LogLine *log_line = &log_file->lines[log_file->num_lines++];
  log_line->line = strdup(line);
  log_line->length = strlen(line);

  return log_line;
}

// Print a log line
void log_line_print(LogLine *log_line) {
  if (log_line == NULL) {
    return;
  }

  printf("%s", log_line->line);
}

// Find all log lines that contain a certain string
void log_file_find_lines(LogFile *log_file, const char *string) {
  if (log_file == NULL || string == NULL) {
    return;
  }

  for (int i = 0; i < log_file->num_lines; i++) {
    LogLine *log_line = &log_file->lines[i];
    if (strstr(log_line->line, string) != NULL) {
      log_line_print(log_line);
    }
  }
}

// Main function
int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <log_file>\n", argv[0]);
    return 1;
  }

  LogFile *log_file = log_file_new(argv[1]);
  if (log_file == NULL) {
    printf("Error opening log file: %s\n", argv[1]);
    return 1;
  }

  while (1) {
    LogLine *log_line = log_file_read_line(log_file);
    if (log_line == NULL) {
      break;
    }

    log_line_print(log_line);
  }

  log_file_free(log_file);

  return 0;
}