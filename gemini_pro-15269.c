//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Log level enum.
enum log_level {
  LOG_LEVEL_DEBUG,
  LOG_LEVEL_INFO,
  LOG_LEVEL_WARN,
  LOG_LEVEL_ERROR,
  LOG_LEVEL_FATAL
};

// Log entry struct.
struct log_entry {
  time_t timestamp;
  enum log_level level;
  char *message;
};

// Log buffer.
struct log_buffer {
  size_t capacity;
  size_t size;
  struct log_entry *entries;
};

// Create a new log buffer.
struct log_buffer *log_buffer_new(size_t capacity) {
  struct log_buffer *buffer = malloc(sizeof(struct log_buffer));
  if (buffer == NULL) {
    return NULL;
  }

  buffer->capacity = capacity;
  buffer->size = 0;
  buffer->entries = malloc(capacity * sizeof(struct log_entry));
  if (buffer->entries == NULL) {
    free(buffer);
    return NULL;
  }

  return buffer;
}

// Free a log buffer.
void log_buffer_free(struct log_buffer *buffer) {
  if (buffer == NULL) {
    return;
  }

  for (size_t i = 0; i < buffer->size; i++) {
    free(buffer->entries[i].message);
  }

  free(buffer->entries);
  free(buffer);
}

// Add a log entry to a log buffer.
void log_buffer_add(struct log_buffer *buffer, enum log_level level, char *message) {
  if (buffer == NULL || buffer->size == buffer->capacity) {
    return;
  }

  struct log_entry entry = {
    .timestamp = time(NULL),
    .level = level,
    .message = strdup(message)
  };

  buffer->entries[buffer->size] = entry;
  buffer->size++;
}

// Get the log level as a string.
char *log_level_to_string(enum log_level level) {
  switch (level) {
    case LOG_LEVEL_DEBUG:
      return "DEBUG";
    case LOG_LEVEL_INFO:
      return "INFO";
    case LOG_LEVEL_WARN:
      return "WARN";
    case LOG_LEVEL_ERROR:
      return "ERROR";
    case LOG_LEVEL_FATAL:
      return "FATAL";
    default:
      return "UNKNOWN";
  }
}

// Print a log buffer to stdout.
void log_buffer_print(struct log_buffer *buffer) {
  if (buffer == NULL) {
    return;
  }

  for (size_t i = 0; i < buffer->size; i++) {
    struct log_entry entry = buffer->entries[i];
    printf("%s: %s: %s\n", ctime(&entry.timestamp), log_level_to_string(entry.level), entry.message);
  }
}

// Main function.
int main(int argc, char *argv[]) {
  // Create a log buffer with a capacity of 100 entries.
  struct log_buffer *buffer = log_buffer_new(100);
  if (buffer == NULL) {
    return EXIT_FAILURE;
  }

  // Add some log entries to the buffer.
  log_buffer_add(buffer, LOG_LEVEL_DEBUG, "This is a debug message.");
  log_buffer_add(buffer, LOG_LEVEL_INFO, "This is an info message.");
  log_buffer_add(buffer, LOG_LEVEL_WARN, "This is a warning message.");
  log_buffer_add(buffer, LOG_LEVEL_ERROR, "This is an error message.");
  log_buffer_add(buffer, LOG_LEVEL_FATAL, "This is a fatal message.");

  // Print the log buffer to stdout.
  log_buffer_print(buffer);

  // Free the log buffer.
  log_buffer_free(buffer);

  return EXIT_SUCCESS;
}