//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  // Define the tasks.
  struct task {
    char *name;
    char *command;
    int delay;
  };

  struct task tasks[] = {
    { "Task 1", "/usr/bin/echo Hello, world!", 1 },
    { "Task 2", "/usr/bin/sleep 5", 5 },
    { "Task 3", "/usr/bin/date", 0 },
    { NULL, NULL, 0 }
  };

  // Create a pipe to communicate with the scheduler.
  int pipefd[2];
  pipe(pipefd);

  // Create the scheduler process.
  pid_t scheduler_pid = fork();
  if (scheduler_pid == 0) {
    // Child process: the scheduler.
    close(pipefd[1]);

    while (1) {
      // Read the next task from the pipe.
      struct task task;
      read(pipefd[0], &task, sizeof(task));

      // If the task is NULL, then all tasks have been completed.
      if (task.name == NULL) {
        break;
      }

      // Create a child process to execute the task.
      pid_t task_pid = fork();
      if (task_pid == 0) {
        // Grandchild process: the task.
        close(pipefd[0]);

        // Sleep for the specified delay.
        sleep(task.delay);

        // Execute the task.
        system(task.command);

        // Exit the task process.
        exit(0);
      }

      // Wait for the task process to complete.
      waitpid(task_pid, NULL, 0);
    }

    // Exit the scheduler process.
    exit(0);
  }

  // Parent process: the client.
  close(pipefd[0]);

  // Write the tasks to the pipe.
  for (int i = 0; tasks[i].name != NULL; i++) {
    write(pipefd[1], &tasks[i], sizeof(tasks[i]));
  }

  // Write a NULL task to the pipe to signal the scheduler that all tasks have been sent.
  struct task null_task = { NULL, NULL, 0 };
  write(pipefd[1], &null_task, sizeof(null_task));

  // Wait for the scheduler process to complete.
  waitpid(scheduler_pid, NULL, 0);

  // Exit the client process.
  return 0;
}