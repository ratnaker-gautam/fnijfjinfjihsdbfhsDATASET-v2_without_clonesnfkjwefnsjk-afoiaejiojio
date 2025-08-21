//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a log line.
#define MAX_LINE_LENGTH 1024

// Define the maximum number of tokens in a log line.
#define MAX_TOKENS 100

// Define the structure of a log line.
typedef struct {
  char *line;
  int num_tokens;
  char *tokens[MAX_TOKENS];
} log_line;

// Read a log line from a file.
char *read_log_line(FILE *file) {
  char *line = NULL;
  size_t len = 0;
  ssize_t read = getline(&line, &len, file);
  if (read == -1) {
    return NULL;
  }
  return line;
}

// Tokenize a log line.
void tokenize_log_line(log_line *log_line) {
  char *line = log_line->line;
  char *token = strtok(line, " ");
  int i = 0;
  while (token != NULL) {
    log_line->tokens[i++] = token;
    token = strtok(NULL, " ");
  }
  log_line->num_tokens = i;
}

// Parse a log line.
void parse_log_line(log_line *log_line) {
  // Get the first token, which is the timestamp.
  char *timestamp = log_line->tokens[0];

  // Get the second token, which is the log level.
  char *log_level = log_line->tokens[1];

  // Get the third token, which is the component.
  char *component = log_line->tokens[2];

  // Get the fourth token, which is the message.
  char *message = log_line->tokens[3];

  // Print the log line.
  printf("%s %s %s %s\n", timestamp, log_level, component, message);
}

// Main function.
int main(int argc, char **argv) {
  // Check if the user specified a log file.
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the log file.
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening log file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Read the log file line by line.
  char *line = NULL;
  while ((line = read_log_line(file)) != NULL) {
    // Tokenize the log line.
    log_line log_line;
    log_line.line = line;
    tokenize_log_line(&log_line);

    // Parse the log line.
    parse_log_line(&log_line);

    // Free the log line.
    free(line);
  }

  // Close the log file.
  fclose(file);

  return EXIT_SUCCESS;
}