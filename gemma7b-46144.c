//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: accurate
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PROC_NUM 20

typedef struct process_info {
  char name[20];
  int pid;
  int status;
  struct process_info* next;
} process_info;

process_info* add_process(process_info* head, char* name, int pid, int status) {
  process_info* new_node = malloc(sizeof(process_info));
  strcpy(new_node->name, name);
  new_node->pid = pid;
  new_node->status = status;
  new_node->next = NULL;

  if (head == NULL) {
    head = new_node;
  } else {
    head->next = new_node;
  }

  return head;
}

void display_processes(process_info* head) {
  printf("Processes:\n");
  for (process_info* current = head; current; current = current->next) {
    printf("%s (PID: %d, Status: %d)\n", current->name, current->pid, current->status);
  }
}

int main() {
  process_info* processes = NULL;

  // Fork and execute processes
  for (int i = 0; i < MAX_PROC_NUM; i++) {
    fork();
    execlp("/bin/sleep", "sleep", "5", NULL);
  }

  // Wait for processes to complete
  wait(NULL);

  // Display processes
  display_processes(processes);

  return 0;
}