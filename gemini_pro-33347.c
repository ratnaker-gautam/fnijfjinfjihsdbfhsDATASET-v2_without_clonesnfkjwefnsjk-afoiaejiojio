//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024

typedef struct {
  char *text;
  int line_num;
  int char_num;
} LogEntry;

LogEntry *parse_log(char *log) {
  LogEntry *entries = malloc(sizeof(LogEntry) * MAX_LOG_SIZE);
  int i = 0;
  char *line = strtok(log, "\n");
  while (line != NULL) {
    entries[i].text = strdup(line);
    entries[i].line_num = i + 1;
    entries[i].char_num = 1;
    for (char *c = line; *c != '\0'; c++) {
      entries[i].char_num++;
    }
    i++;
    line = strtok(NULL, "\n");
  }
  return entries;
}

void print_log(LogEntry *entries) {
  for (int i = 0; entries[i].text != NULL; i++) {
    printf("%d:%d %s\n", entries[i].line_num, entries[i].char_num, entries[i].text);
  }
}

int main() {
  char *log =
      "Lorem ipsum dolor sit amet, consectetur adipiscing elit.\n"
      "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.\n"
      "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat.\n"
      "Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur.\n"
      "Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.";

  LogEntry *entries = parse_log(log);
  print_log(entries);

  for (int i = 0; entries[i].text != NULL; i++) {
    free(entries[i].text);
  }
  free(entries);

  return 0;
}