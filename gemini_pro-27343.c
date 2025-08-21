//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 80 /* 80 chars per line, per command */

char *args[MAX_LINE / 2 + 1]; /* command line (of 80) has max 40 arguments */

int main(void) {
    int should_run = 1; /* flag to determine when to exit program */
    while (should_run) {
        printf("osh> "); /* print shell prompt */
        fflush(stdout);

        char line[MAX_LINE];
        fgets(line, MAX_LINE, stdin); /* read user input */

        if (strcmp(line, "exit\n") == 0) { /* check for "exit" command */
            should_run = 0; /* set flag to exit program */
            continue;
        }

        int num_args = parse_args(line, args); /* parse command line into arguments */

        if (num_args == -1) { /* check for invalid command line */
            printf("Invalid command line. Please try again.\n");
            continue;
        }

        pid_t pid = fork(); /* fork a new process */

        if (pid == -1) { /* check for fork error */
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) { /* child process */
            execvp(args[0], args); /* execute the command */
            perror("execvp"); /* if error, print error message and exit */
            exit(EXIT_FAILURE);
        } else { /* parent process */
            int status;
            waitpid(pid, &status, 0); /* wait for child process to finish */

            if (WIFEXITED(status)) { /* check if child process exited normally */
                printf("Child process exited with status %d.\n", WEXITSTATUS(status));
            } else { /* check if child process exited abnormally */
                printf("Child process exited abnormally.\n");
            }
        }
    }

    return EXIT_SUCCESS;
}

int parse_args(char *line, char *args[]) {
    int num_args = 0;
    char *token = strtok(line, " "); /* get first argument */

    while (token != NULL && num_args < MAX_LINE / 2) { /* while there are arguments and we haven't reached the limit */
        args[num_args] = token; /* store argument in array */
        num_args++; /* increment number of arguments */
        token = strtok(NULL, " "); /* get next argument */
    }

    args[num_args] = NULL; /* terminate array with NULL */

    if (num_args == 0) { /* check for empty command line */
        return -1;
    }

    return num_args;
}