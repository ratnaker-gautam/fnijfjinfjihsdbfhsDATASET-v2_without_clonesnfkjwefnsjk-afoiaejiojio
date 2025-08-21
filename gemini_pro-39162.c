//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the log entry structure
typedef struct log_entry {
  time_t timestamp;
  char *message;
} log_entry;

// Define the log file name
#define LOG_FILE "log.txt"

// Function to write a log entry to a file
void write_log_entry(log_entry *entry) {
  // Open the log file in append mode
  FILE *fp = fopen(LOG_FILE, "a");
  if (fp == NULL) {
    perror("Error opening log file");
    return;
  }

  // Write the timestamp
  fprintf(fp, "%ld ", entry->timestamp);

  // Write the message
  fprintf(fp, "%s\n", entry->message);

  // Close the log file
  fclose(fp);
}

// Function to generate a random log entry
log_entry *generate_log_entry() {
  // Allocate memory for the log entry
  log_entry *entry = malloc(sizeof(log_entry));
  if (entry == NULL) {
    perror("Error allocating memory for log entry");
    return NULL;
  }

  // Generate a random timestamp
  entry->timestamp = time(NULL);

  // Generate a random message
  int message_length = rand() % 100 + 1;
  entry->message = malloc(message_length + 1);
  if (entry->message == NULL) {
    perror("Error allocating memory for log entry message");
    free(entry);
    return NULL;
  }
  for (int i = 0; i < message_length; i++) {
    entry->message[i] = 'a' + rand() % 26;
  }
  entry->message[message_length] = '\0';

  // Return the log entry
  return entry;
}

// Function to generate a random number of log entries
void generate_log_entries(int num_entries) {
  // Generate the log entries
  for (int i = 0; i < num_entries; i++) {
    log_entry *entry = generate_log_entry();
    if (entry == NULL) {
      perror("Error generating log entry");
      continue;
    }

    // Write the log entry to a file
    write_log_entry(entry);

    // Free the memory allocated for the log entry
    free(entry->message);
    free(entry);
  }
}

// Main function
int main() {
  // Generate a random number of log entries
  generate_log_entries(1000);

  return 0;
}