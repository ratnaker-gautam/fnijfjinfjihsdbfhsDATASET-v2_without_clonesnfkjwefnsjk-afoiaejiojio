//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100

int process_count = 0;
pid_t process_list[MAX_PROCESSES];

void sigchld_handler(int signum) {
  while (waitpid(-1, NULL, WNOHANG) > 0) {
    for (int i = 0; i < process_count; i++) {
      if (process_list[i] == -1) {
        process_list[i] = waitpid(-1, NULL, WNOHANG);
        break;
      }
    }
    process_count--;
  }
}

int main() {
  signal(SIGCHLD, sigchld_handler);

  int pid;
  while ((pid = fork()) > 0) {
    process_list[process_count++] = pid;
  }

  while (1) {
    sleep(1);

    printf("\nProcess ID\tStatus\n");
    for (int i = 0; i < process_count; i++) {
      if (process_list[i]!= -1) {
        int status;
        waitpid(process_list[i], &status, WNOHANG);
        printf("%d\t", process_list[i]);
        if (WIFEXITED(status)) {
          printf("Exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
          printf("Killed by signal %d\n", WTERMSIG(status));
        } else {
          printf("Unknown status\n");
        }
      }
    }
  }

  return 0;
}