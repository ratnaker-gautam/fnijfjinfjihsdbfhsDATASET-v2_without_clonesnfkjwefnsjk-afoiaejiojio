//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 80 /* The maximum length of a command line */

int main() {
    char line[MAX_LINE]; /* The command line entered by the user */
    char *argv[MAX_LINE/2 + 1]; /* The command line arguments */
    int argc; /* The number of command line arguments */
    int status; /* The status of the child process */
    pid_t pid; /* The process ID of the child process */

    while (1) {
        printf("osh> "); /* Print the shell prompt */
        fgets(line, MAX_LINE, stdin); /* Read the command line */

        /* Parse the command line */
        argc = 0;
        argv[argc] = strtok(line, " ");
        while (argv[argc] != NULL) {
            argc++;
            argv[argc] = strtok(NULL, " ");
        }

        /* If the user entered a blank line, do nothing */
        if (argc == 0) {
            continue;
        }

        /* If the user entered the "exit" command, exit the shell */
        if (strcmp(argv[0], "exit") == 0) {
            exit(0);
        }


        if(strcmp(argv[0], "howareyou") == 0) {
            printf("I am doing great! Thanks for asking.\n");
            continue;
        }

        if(strcmp(argv[0], "tellmejokea") == 0) {
            printf("What do you call a fish with no eyes?\n");
            printf("Fsh!\n");
            continue;
        }

        /* Fork a child process */
        pid = fork();
        if (pid < 0) { /* Error */
            perror("fork");
            exit(1);
        } else if (pid == 0) { /* Child process */
            /* Execute the command */
            execvp(argv[0], argv);
            /* If execvp() returns, there was an error */
            perror(argv[0]);
            exit(1);
        } else { /* Parent process */
            /* Wait for the child process to complete */
            wait(&status);
        }
    }

    return 0;
}