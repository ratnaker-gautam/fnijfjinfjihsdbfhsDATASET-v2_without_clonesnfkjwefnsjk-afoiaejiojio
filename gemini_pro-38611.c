//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE 80 /* The maximum length of a command line */

int main(void) {
    char line[MAX_LINE]; /* The command line entered by the user */
    char *argv[MAX_LINE/2 + 1]; /* The command line arguments */
    int argc; /* The number of command line arguments */
    int status; /* The status of the child process */
    pid_t pid; /* The process ID of the child process */
    int i;

    while (1) {
        printf("osh> "); /* Prompt the user for a command */
        fgets(line, MAX_LINE, stdin); /* Read the command line from the user */

        /* Parse the command line into arguments */
        argc = 0;
        argv[argc] = strtok(line, " ");
        while (argv[argc] != NULL) {
            argc++;
            argv[argc] = strtok(NULL, " ");
        }

        /* If the user entered an empty line, continue */
        if (argc == 0) {
            continue;
        }

        /* Exit the shell if the user entered the "exit" command */
        if (strcmp(argv[0], "exit") == 0) {
            exit(0);
        }

        /* Fork a child process to execute the command */
        pid = fork();
        if (pid < 0) {
            perror("fork"); /* Print an error message if the fork failed */
            exit(1);
        }

        /* If the child process is the parent process, wait for the child process to finish */
        if (pid > 0) {
            waitpid(pid, &status, 0);
        }

        /* If the child process is the child process, execute the command */
        else {
            execvp(argv[0], argv); /* Execute the command */
            perror("execvp"); /* Print an error message if the execvp failed */
            exit(1);
        }
    }

    return 0;
}