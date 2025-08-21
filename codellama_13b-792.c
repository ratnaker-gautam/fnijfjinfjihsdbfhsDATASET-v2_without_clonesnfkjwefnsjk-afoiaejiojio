//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 100

struct process {
  pid_t pid;
  char name[100];
  int cpu_usage;
  int mem_usage;
};

void print_processes(struct process* processes, int num_processes) {
  int i;
  for (i = 0; i < num_processes; i++) {
    printf("%d\t%s\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].mem_usage);
  }
}

int main(int argc, char** argv) {
  struct process processes[MAX_PROCESSES];
  int num_processes = 0;
  int i;

  while (num_processes < MAX_PROCESSES) {
    processes[num_processes].pid = fork();
    if (processes[num_processes].pid == 0) {
      // Child process
      sleep(1);
      exit(0);
    } else if (processes[num_processes].pid > 0) {
      // Parent process
      num_processes++;
    } else {
      // Error
      perror("fork");
      exit(1);
    }
  }

  for (i = 0; i < num_processes; i++) {
    waitpid(processes[i].pid, &processes[i].cpu_usage, 0);
    processes[i].mem_usage = 0; // TODO: get memory usage
  }

  print_processes(processes, num_processes);

  return 0;
}