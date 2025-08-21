//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct LogEntry {
  char *message;
  size_t message_len;
  char *timestamp;
  size_t timestamp_len;
  char *level;
  size_t level_len;
} LogEntry;

LogEntry *parse_log_entry(char *line) {
  LogEntry *entry = malloc(sizeof(LogEntry));
  if (!entry) {
    return NULL;
  }

  char *message = strchr(line, ' ');
  if (!message) {
    free(entry);
    return NULL;
  }

  char *timestamp = strchr(message, '[');
  if (!timestamp) {
    free(entry);
    return NULL;
  }

  char *level = strchr(timestamp, ']');
  if (!level) {
    free(entry);
    return NULL;
  }

  entry->message = strdup(message);
  if (!entry->message) {
    free(entry);
    return NULL;
  }

  entry->timestamp = strdup(timestamp);
  if (!entry->timestamp) {
    free(entry->message);
    free(entry);
    return NULL;
  }

  entry->level = strdup(level);
  if (!entry->level) {
    free(entry->message);
    free(entry->timestamp);
    free(entry);
    return NULL;
  }

  entry->message_len = strlen(entry->message);
  entry->timestamp_len = strlen(entry->timestamp);
  entry->level_len = strlen(entry->level);

  return entry;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <log file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *file = fopen(argv[1], "r");
  if (!file) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[1024];
  while (fgets(line, sizeof(line), file)) {
    LogEntry *entry = parse_log_entry(line);
    if (!entry) {
      continue;
    }

    printf("%s %s %s\n", entry->timestamp, entry->level, entry->message);

    free(entry->message);
    free(entry->timestamp);
    free(entry->level);
    free(entry);
  }

  fclose(file);

  return EXIT_SUCCESS;
}