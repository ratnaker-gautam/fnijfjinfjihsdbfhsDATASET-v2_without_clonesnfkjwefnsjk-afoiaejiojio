//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: asynchronous
#include <stdio.h>
#include <sys/wait.h>

#define MAX_PROC_NUM 10

int main() {
  int i, pid, status, proc_num = 0;
  char cmd[256];

  // Allocate memory for process status array
  int *stat_arr = malloc(MAX_PROC_NUM * sizeof(int));

  // Loop to get process information
  while (proc_num < MAX_PROC_NUM) {
    printf("Enter command for process %d: ", proc_num + 1);
    scanf("%s", cmd);

    // Create and fork a child process
    pid = fork();

    // If the child process is created successfully
    if (pid == 0) {
      // Execute the command
      execlp("/bin/bash", "/bin/bash", "-c", cmd, NULL);
    } else if (pid > 0) {
      // Parent process waits for the child process to complete
      wait(&status);

      // Store the child process status in the array
      stat_arr[proc_num] = status;

      // Increment the process number
      proc_num++;
    } else {
      // Error in fork()
      printf("Error in fork()!\n");
    }
  }

  // Print the process status
  for (i = 0; i < proc_num; i++) {
    printf("Process %d status: ", i + 1);
    print_status(stat_arr[i]);
  }

  free(stat_arr);
  return 0;
}

void print_status(int status) {
  int exit_status = WEXITSTATUS(status);

  if (exit_status == 0) {
    printf("Exit status: Success\n");
  } else {
    printf("Exit status: Failure\n");
  }

  if (WIFEXITED(status)) {
    printf("Cause of exit: Exit\n");
  } else if (WIFSIGNALED(status)) {
    printf("Cause of exit: Signal %d\n", WTERMSIG(status));
  } else {
    printf("Cause of exit: Unknown\n");
  }
}