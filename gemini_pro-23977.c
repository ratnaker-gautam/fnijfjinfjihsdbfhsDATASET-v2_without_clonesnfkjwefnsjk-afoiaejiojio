//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define NUM_TASKS 10

int main() {
    // Create an array of tasks.
    char *tasks[] = {
        "task1.sh", "task2.sh", "task3.sh", "task4.sh", "task5.sh",
        "task6.sh", "task7.sh", "task8.sh", "task9.sh", "task10.sh"
    };

    // Create a pipe for communication between the parent and child processes.
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork a child process for each task.
    for (int i = 0; i < NUM_TASKS; i++) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        }

        if (pid == 0) {
            // Child process.
            
            // Close the read end of the pipe.
            close(pipefd[0]);

            // Execute the task.
            execlp(tasks[i], tasks[i], NULL);

            // If execlp fails, print an error message and exit.
            perror("execlp");
            exit(1);
        }
    }

    // Parent process.

    // Close the write end of the pipe.
    close(pipefd[1]);

    // Wait for all child processes to finish.
    for (int i = 0; i < NUM_TASKS; i++) {
        int status;
        wait(&status);
    }

    // Read the output from the child processes.
    char buffer[1024];
    while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
        // Print the output.
        printf("%s", buffer);
    }

    // Close the pipe.
    close(pipefd[0]);

    return 0;
}