//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000

typedef struct {
  char ip[16];
  char date[32];
  char url[256];
} log_entry;

int main() {
  FILE *log_file;
  char log_line[512];
  log_entry log_entries[MAX_LOG_ENTRIES];
  int num_entries = 0;

  // Open the log file
  log_file = fopen("access.log", "r");
  if (log_file == NULL) {
    printf("Error: Could not open log file.\n");
    exit(1);
  }

  // Read in the log lines
  while (fgets(log_line, sizeof(log_line), log_file)!= NULL) {
    if (num_entries >= MAX_LOG_ENTRIES) {
      printf("Warning: Log is full. Discarding new entries.\n");
      break;
    }

    // Parse the log line
    char *ip_start = strstr(log_line, " ");
    if (ip_start == NULL) {
      continue;
    }
    ip_start += 1;
    strncpy(log_entries[num_entries].ip, ip_start, sizeof(log_entries[num_entries].ip) - 1);

    char *date_start = strstr(log_line, " ");
    if (date_start == NULL) {
      continue;
    }
    date_start += 1;
    strncpy(log_entries[num_entries].date, date_start, sizeof(log_entries[num_entries].date) - 1);

    char *url_start = strstr(log_line, " ");
    if (url_start == NULL) {
      continue;
    }
    url_start += 1;
    strncpy(log_entries[num_entries].url, url_start, sizeof(log_entries[num_entries].url) - 1);

    num_entries++;
  }

  // Close the log file
  fclose(log_file);

  // Print out the log entries
  printf("Log Entries:\n");
  for (int i = 0; i < num_entries; i++) {
    printf("IP: %s\nDate: %s\nURL: %s\n", log_entries[i].ip, log_entries[i].date, log_entries[i].url);
  }

  return 0;
}