//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/sysctl.h>

#define MAX_PROC_NAME_LEN 256

typedef struct process_info {
  char name[MAX_PROC_NAME_LEN];
  int pid;
  struct process_info* next;
} process_info;

process_info* get_process_info() {
  FILE* f = popen("/proc/self/stat", "r");
  char buf[256];
  fscanf(f, "%d", &buf);
  process_info* pi = malloc(sizeof(process_info));
  strcpy(pi->name, buf);
  pi->pid = getpid();
  pi->next = NULL;
  return pi;
}

void print_process_info(process_info* pi) {
  printf("Process name: %s\n", pi->name);
  printf("PID: %d\n", pi->pid);
  printf("------------------------\n");
}

int main() {
  process_info* head = NULL;
  while (1) {
    process_info* new_pi = get_process_info();
    if (new_pi) {
      new_pi->next = head;
      head = new_pi;
    } else {
      break;
    }
  }

  printf("List of processes:\n");
  for (process_info* pi = head; pi; pi = pi->next) {
    print_process_info(pi);
  }

  return 0;
}