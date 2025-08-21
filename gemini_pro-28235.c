//GEMINI-pro DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    // Gasp! I can't believe we're actually going to write a full-fledged C program!

    // First, let's declare a few variables.
    int child_pid;     // The PID of our child process
    int status;        // The status of the child process
    char *args[] = {"ls", "-l", NULL}; // The arguments for our child process
    char buffer[1024]; // A buffer for reading output from the child process

    // Now, let's fork a child process.
    child_pid = fork();
    
    // Oops, did we forget to check the return value of fork()?
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    // We're in the parent process. Let's wait for the child to finish.
    if (child_pid > 0) {
        wait(&status);

        // Now, let's read the output from the child process.
        FILE *fp = fopen("/tmp/output.txt", "r");
        if (fp == NULL) {
            perror("fopen");
            exit(1);
        }

        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            printf("%s", buffer);
        }

        fclose(fp);
    }
    // We're in the child process. Let's do some work!
    else {
        // Redirect stdout to a file.
        freopen("/tmp/output.txt", "w", stdout);

        // Execute the 'ls -l' command.
        execvp(args[0], args);
    }

    // Everything worked! Let's exit gracefully.
    exit(0);
}