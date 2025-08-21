//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: optimized
/*
 * Log Analysis Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_ENTRIES 1000

struct LogEntry {
  char ip_address[16];
  char username[32];
  char time[16];
  char message[256];
};

int main() {
  FILE *fp;
  char line[MAX_LINE_LENGTH];
  char *token;
  int line_count = 0;
  int log_entries_count = 0;
  struct LogEntry log_entries[MAX_LOG_ENTRIES];

  fp = fopen("log.txt", "r");
  if (fp == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    line_count++;
    token = strtok(line, " ");
    if (token != NULL) {
      strcpy(log_entries[log_entries_count].ip_address, token);
      token = strtok(NULL, " ");
      if (token != NULL) {
        strcpy(log_entries[log_entries_count].username, token);
        token = strtok(NULL, " ");
        if (token != NULL) {
          strcpy(log_entries[log_entries_count].time, token);
          token = strtok(NULL, " ");
          if (token != NULL) {
            strcpy(log_entries[log_entries_count].message, token);
            log_entries_count++;
          }
        }
      }
    }
  }

  fclose(fp);

  printf("Total number of log entries: %d\n", log_entries_count);
  for (int i = 0; i < log_entries_count; i++) {
    printf("%s %s %s %s\n", log_entries[i].ip_address, log_entries[i].username,
                            log_entries[i].time, log_entries[i].message);
  }

  return 0;
}