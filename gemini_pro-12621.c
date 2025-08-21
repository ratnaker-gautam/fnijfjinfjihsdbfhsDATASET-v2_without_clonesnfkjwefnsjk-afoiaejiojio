//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

FILE *log_file;

// Open the log file
void open_log_file() {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  char filename[100];
  strftime(filename, sizeof(filename), "log-%Y-%m-%d.txt", tm);

  log_file = fopen(filename, "a");
  if (log_file == NULL) {
    perror("Error opening log file");
    exit(EXIT_FAILURE);
  }
}

// Close the log file
void close_log_file() {
  fclose(log_file);
}

// Write a message to the log file
void log_message(char *message) {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  char timestamp[100];
  strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

  fprintf(log_file, "%s: %s\n", timestamp, message);
}

// Main program
int main() {
  open_log_file();

  log_message("Starting program");

  // Do something that could generate log messages

  log_message("Ending program");

  close_log_file();

  return EXIT_SUCCESS;
}