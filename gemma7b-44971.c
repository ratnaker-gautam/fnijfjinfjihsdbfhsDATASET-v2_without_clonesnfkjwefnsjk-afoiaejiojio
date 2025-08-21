//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: calm
#include <stdio.h>
#include <sys/sysctl.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROC_NUM 1024

typedef struct process_info {
  char name[256];
  int pid;
  long memory_usage;
  long cpu_usage;
  struct process_info* next;
} process_info;

process_info* get_process_info(int pid) {
  process_info* head = NULL;
  process_info* current = NULL;

  if (head == NULL) {
    head = malloc(sizeof(process_info));
    current = head;
  } else {
    current = head;
    while (current->next) {
      current = current->next;
    }
    current->next = malloc(sizeof(process_info));
    current = current->next;
  }

  current->pid = pid;
  current->name[0] = '\0';
  current->memory_usage = 0;
  current->cpu_usage = 0;

  return head;
}

int main() {
  int i, k;
  process_info* processes = NULL;
  char** column_names = NULL;
  char** data_rows = NULL;

  column_names = malloc(sizeof(char*) * 5);
  data_rows = malloc(sizeof(char*) * MAX_PROC_NUM);

  column_names[0] = "Process Name";
  column_names[1] = "PID";
  column_names[2] = "Memory Usage";
  column_names[3] = "CPU Usage";

  processes = get_process_info(0);

  for (i = 0; processes; i++) {
    data_rows[i] = malloc(sizeof(char) * 256);
    snprintf(data_rows[i], 256, "%s", processes->name);
    snprintf(data_rows[i] + 25, 256, "%d", processes->pid);
    snprintf(data_rows[i] + 50, 256, "%ld", processes->memory_usage);
    snprintf(data_rows[i] + 100, 256, "%ld", processes->cpu_usage);
    processes = processes->next;
  }

  k = 0;
  for (i = 0; column_names[i]; i++) {
    printf("%s ", column_names[i]);
  }
  printf("\n");

  for (i = 0; data_rows[i]; i++) {
    for (k = 0; column_names[k]; k++) {
      printf("%s ", data_rows[i][k]);
    }
    printf("\n");
  }

  free(column_names);
  free(data_rows);

  return 0;
}