//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: satisfied
// Log analysis example program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_LOG_LEN 10000

typedef struct {
  char line[MAX_LINE_LEN];
  int line_num;
  int num_errors;
} log_entry_t;

void print_log_entry(log_entry_t entry) {
  printf("[%d] %s\n", entry.line_num, entry.line);
}

int main(int argc, char *argv[]) {
  FILE *fp;
  char line[MAX_LINE_LEN];
  int line_num = 0;
  int num_errors = 0;
  log_entry_t log_entries[MAX_LOG_LEN];
  int i;

  if (argc != 2) {
    printf("Usage: %s <log_file>\n", argv[0]);
    return 1;
  }

  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error opening file %s\n", argv[1]);
    return 1;
  }

  while (fgets(line, MAX_LINE_LEN, fp) != NULL) {
    line_num++;
    log_entries[line_num].line_num = line_num;
    strcpy(log_entries[line_num].line, line);
    if (strstr(line, "ERROR") != NULL) {
      num_errors++;
      log_entries[line_num].num_errors = num_errors;
    }
  }

  for (i = 1; i <= line_num; i++) {
    print_log_entry(log_entries[i]);
  }

  fclose(fp);
  return 0;
}