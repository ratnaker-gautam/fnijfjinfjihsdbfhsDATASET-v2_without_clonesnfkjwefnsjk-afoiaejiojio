//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINE_SIZE 1024

typedef struct {
  char *line;
  time_t timestamp;
} LogEntry;

LogEntry *parse_log_line(char *line) {
  LogEntry *entry = malloc(sizeof(LogEntry));
  if (entry == NULL) {
    return NULL;
  }

  entry->line = strdup(line);
  if (entry->line == NULL) {
    free(entry);
    return NULL;
  }

  char *timestamp_str = strtok(line, " ");
  if (timestamp_str == NULL) {
    free(entry->line);
    free(entry);
    return NULL;
  }

  entry->timestamp = atoi(timestamp_str);

  return entry;
}

void free_log_entry(LogEntry *entry) {
  if (entry == NULL) {
    return;
  }

  free(entry->line);
  free(entry);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s log_file\n", argv[0]);
    return 1;
  }

  FILE *log_file = fopen(argv[1], "r");
  if (log_file == NULL) {
    perror("fopen");
    return 1;
  }

  char line[MAX_LOG_LINE_SIZE];
  while (fgets(line, sizeof(line), log_file) != NULL) {
    LogEntry *entry = parse_log_line(line);
    if (entry == NULL) {
      perror("parse_log_line");
      fclose(log_file);
      return 1;
    }

    printf("%s\n", entry->line);
    free_log_entry(entry);
  }

  fclose(log_file);
  return 0;
}