//GEMINI-pro DATASET v1.0 Category: System administration ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// A serene function to spawn a child process
void spawnChild(const char *command) {
    pid_t child_pid = fork();
    if (child_pid == 0) {
        // I am the child
        execlp(command, command, NULL);
        // If execlp returns, something went wrong
        perror("execlp failed");
        exit(EXIT_FAILURE);
    } else if (child_pid > 0) {
        // I am the parent
        printf("Child process with PID %d has been spawned.\n", child_pid);
        int status;
        waitpid(child_pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d.\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process was terminated by signal %d.\n", WTERMSIG(status));
        }
    } else {
        // fork failed
        perror("fork failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    // Let us create some peace and quiet by spawning a child process that counts to 10
    spawnChild("count");

    // While the child is counting, let us enjoy the silence
    printf("The parent process is taking a break while the child counts to 10.\n");
    sleep(5);

    // Now let us check if the child has finished counting
    printf("Checking if the child process has finished counting.\n");
    int status;
    pid_t child_pid = waitpid(-1, &status, WNOHANG);
    if (child_pid == 0) {
        printf("Child process is still counting.\n");
    } else if (child_pid > 0) {
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d.\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process was terminated by signal %d.\n", WTERMSIG(status));
        }
    } else {
        perror("waitpid failed");
        exit(EXIT_FAILURE);
    }

    // Now let us join the child process and let it rest in peace
    printf("Joining the child process and letting it rest in peace.\n");
    child_pid = waitpid(-1, &status, 0);
    if (WIFEXITED(status)) {
        printf("Child process exited with status %d.\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Child process was terminated by signal %d.\n", WTERMSIG(status));
    }

    // May all processes rest in peace
    printf("May all processes rest in peace.\n");
    exit(EXIT_SUCCESS);
}