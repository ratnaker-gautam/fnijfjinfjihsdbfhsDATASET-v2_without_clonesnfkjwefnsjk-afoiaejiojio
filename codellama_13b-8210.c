//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: grateful
// Example program to demonstrate a unique C system event logger
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store system event information
struct event {
  char event_type[10];
  char event_time[20];
  char event_message[100];
};

// Function to log a system event
void log_event(struct event e) {
  // Get the current time
  time_t t = time(NULL);
  struct tm *time_struct = localtime(&t);

  // Format the time
  char time_string[20];
  strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", time_struct);

  // Create the log message
  char log_message[100];
  sprintf(log_message, "%s %s %s", e.event_type, time_string, e.event_message);

  // Write the log message to the file
  FILE *fp = fopen("event_log.txt", "a");
  if (fp == NULL) {
    printf("Failed to open event_log.txt\n");
    exit(1);
  }
  fprintf(fp, "%s\n", log_message);
  fclose(fp);
}

// Function to retrieve system events from the log file
void get_events() {
  // Open the log file
  FILE *fp = fopen("event_log.txt", "r");
  if (fp == NULL) {
    printf("Failed to open event_log.txt\n");
    exit(1);
  }

  // Read the log file line by line
  char line[100];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Parse the log message
    char event_type[10];
    char event_time[20];
    char event_message[100];
    sscanf(line, "%s %s %s", event_type, event_time, event_message);

    // Print the event information
    printf("%s %s %s\n", event_type, event_time, event_message);
  }

  // Close the log file
  fclose(fp);
}

int main() {
  // Create a system event
  struct event e;
  strcpy(e.event_type, "INFO");
  strcpy(e.event_message, "System started");

  // Log the system event
  log_event(e);

  // Get the system events from the log file
  get_events();

  return 0;
}