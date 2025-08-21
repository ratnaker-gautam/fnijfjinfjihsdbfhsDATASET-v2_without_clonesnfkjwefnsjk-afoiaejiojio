//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINE_LENGTH 1024

struct LogEntry {
  time_t timestamp;
  char *message;
};

struct LogFile {
  FILE *file;
  long current_line;
};

struct LogFile *open_log_file(const char *filename) {
  struct LogFile *log_file = malloc(sizeof(struct LogFile));
  if (!log_file) {
    return NULL;
  }

  log_file->file = fopen(filename, "r");
  if (!log_file->file) {
    free(log_file);
    return NULL;
  }

  log_file->current_line = 0;

  return log_file;
}

void close_log_file(struct LogFile *log_file) {
  if (!log_file) {
    return;
  }

  fclose(log_file->file);
  free(log_file);
}

struct LogEntry *read_log_entry(struct LogFile *log_file) {
  if (!log_file) {
    return NULL;
  }

  char line[MAX_LOG_LINE_LENGTH];
  if (!fgets(line, MAX_LOG_LINE_LENGTH, log_file->file)) {
    return NULL;
  }

  log_file->current_line++;

  struct LogEntry *log_entry = malloc(sizeof(struct LogEntry));
  if (!log_entry) {
    return NULL;
  }

  log_entry->timestamp = time(NULL);
  log_entry->message = strdup(line);

  return log_entry;
}

void free_log_entry(struct LogEntry *log_entry) {
  if (!log_entry) {
    return;
  }

  free(log_entry->message);
  free(log_entry);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
    return EXIT_FAILURE;
  }

  struct LogFile *log_file = open_log_file(argv[1]);
  if (!log_file) {
    fprintf(stderr, "Error opening log file %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  struct LogEntry *log_entry;
  while ((log_entry = read_log_entry(log_file))) {
    printf("%ld: %s", log_entry->timestamp, log_entry->message);
    free_log_entry(log_entry);
  }

  close_log_file(log_file);

  return EXIT_SUCCESS;
}