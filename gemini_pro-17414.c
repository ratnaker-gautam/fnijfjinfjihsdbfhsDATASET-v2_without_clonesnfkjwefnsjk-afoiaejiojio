//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

// Process Juliet
int main() {
    pid_t pid;  // ID of Romeo
    int status;  // Status of Romeo
    int pfd[2];  // Pipe for communication

    if (pipe(pfd) == -1) {  // Error creating pipe
        perror("pipe");
        exit(1);
    }

    pid = fork();  // Create Romeo
    if (pid == -1) {  // Error creating Romeo
        perror("fork");
        exit(1);
    } else if (pid == 0) {  // Romeo
        close(pfd[0]);  // Close unused read end
        dup2(pfd[1], STDOUT_FILENO);  // Redirect stdout to pipe

        char *argv[] = { "ps", "-axjf", NULL };
        execvp("ps", argv);  // Execute ps with specified arguments

        perror("execvp");  // Error executing ps
        exit(1);
    } else {  // Juliet
        close(pfd[1]);  // Close unused write end
        
        // Receive message from Romeo
        char message[1024];
        read(pfd[0], message, sizeof(message));

        // Print message to her parents
        printf("From Romeo: %s\n", message);

        // Wait for Romeo to finish
        wait(&status);
        if (WIFEXITED(status)) {
            printf("Romeo exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Romeo was terminated by signal %d\n", WTERMSIG(status));
        }
    }

    return 0;
}