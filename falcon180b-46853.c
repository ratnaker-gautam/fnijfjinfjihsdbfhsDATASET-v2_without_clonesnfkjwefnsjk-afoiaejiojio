//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <linux/kd.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 1024

typedef struct {
  char command[MAX_COMMAND_LENGTH];
  char args[MAX_ARG_LENGTH];
  pid_t pid;
  int status;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void launch_process(char* command, char* args) {
  process_t* process = &processes[num_processes];
  strcpy(process->command, command);
  strcpy(process->args, args);
  process->pid = fork();

  if (process->pid == -1) {
    printf("Error forking process: %s\n", strerror(errno));
    exit(1);
  } else if (process->pid == 0) {
    execlp(command, command, args, NULL);
    exit(1);
  } else {
    num_processes++;
  }
}

void kill_process(int pid) {
  for (int i = 0; i < num_processes; i++) {
    if (processes[i].pid == pid) {
      kill(pid, SIGKILL);
      waitpid(pid, &processes[i].status, WNOHANG);
      num_processes--;
      break;
    }
  }
}

void monitor_processes() {
  while (num_processes > 0) {
    usleep(100000);

    for (int i = 0; i < num_processes; i++) {
      if (processes[i].status == -1) {
        printf("Process %d terminated.\n", processes[i].pid);
        continue;
      }

      int status;
      waitpid(processes[i].pid, &status, WNOHANG);

      if (status == -1) {
        continue;
      }

      if (WIFEXITED(status)) {
        printf("Process %d exited with status %d.\n", processes[i].pid, WEXITSTATUS(status));
      } else if (WIFSIGNALED(status)) {
        printf("Process %d terminated by signal %d.\n", processes[i].pid, WTERMSIG(status));
      } else {
        printf("Process %d status unknown.\n", processes[i].pid);
      }
    }
  }
}

int main() {
  launch_process("/bin/bash", "-c 'while true; do echo Hello, world!; sleep 1; done'");
  launch_process("/bin/bash", "-c 'while true; do echo Goodbye, world!; sleep 1; done'");

  monitor_processes();

  return 0;
}