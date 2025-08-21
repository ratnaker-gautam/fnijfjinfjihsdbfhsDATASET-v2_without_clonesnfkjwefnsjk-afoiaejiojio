//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

struct Process {
  char name[100];
  int pid;
  int priority;
  int memory;
};

struct Process processes[MAX_PROCESSES];
int num_processes = 0;

void print_processes() {
  printf("+------------------------------+\n");
  printf("|  Process Viewer              |\n");
  printf("+------------------------------+\n");
  for (int i = 0; i < num_processes; i++) {
    printf("| %-20s | %-5d | %-5d | %-5d |\n",
           processes[i].name,
           processes[i].pid,
           processes[i].priority,
           processes[i].memory);
  }
  printf("+------------------------------+\n");
}

void add_process(char *name, int pid, int priority, int memory) {
  if (num_processes >= MAX_PROCESSES) {
    printf("Error: Too many processes.\n");
    return;
  }
  strcpy(processes[num_processes].name, name);
  processes[num_processes].pid = pid;
  processes[num_processes].priority = priority;
  processes[num_processes].memory = memory;
  num_processes++;
}

void remove_process(int pid) {
  int i;
  for (i = 0; i < num_processes; i++) {
    if (processes[i].pid == pid) {
      break;
    }
  }
  if (i == num_processes) {
    printf("Error: Process not found.\n");
    return;
  }
  memmove(&processes[i], &processes[i + 1], (num_processes - i - 1) * sizeof(struct Process));
  num_processes--;
}

int main() {
  add_process("A", 1, 10, 100);
  add_process("B", 2, 20, 200);
  add_process("C", 3, 30, 300);
  print_processes();
  remove_process(2);
  print_processes();
  return 0;
}