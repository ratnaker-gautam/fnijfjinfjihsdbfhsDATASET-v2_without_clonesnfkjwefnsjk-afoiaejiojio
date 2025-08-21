//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/sysctl.h>

#define MAX_PROC_NUM 256

typedef struct Process {
  char name[256];
  int pid;
  struct Process* next;
} Process;

Process* process_list = NULL;

void add_process(char* name, int pid) {
  Process* new_process = malloc(sizeof(Process));
  strcpy(new_process->name, name);
  new_process->pid = pid;
  new_process->next = process_list;
  process_list = new_process;
}

void print_processes() {
  Process* current_process = process_list;
  while (current_process) {
    printf("%s (PID: %d)\n", current_process->name, current_process->pid);
    current_process = current_process->next;
  }
}

int main() {
  char command[256];
  int pid;

  while (1) {
    printf("Enter command: ");
    scanf("%s", command);

    if (strcmp(command, "quit") == 0) {
      break;
    }

    pid = fork();

    if (pid == 0) {
      execvp(command, command);
    } else if (pid > 0) {
      add_process(command, pid);
    } else {
      perror("Error");
    }
  }

  print_processes();

  return 0;
}