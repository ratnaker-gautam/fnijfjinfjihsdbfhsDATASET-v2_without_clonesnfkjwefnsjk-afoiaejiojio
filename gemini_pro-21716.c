//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFSIZE 1024

int main(int argc, char *argv[])
{
    char buf[BUFSIZE];
    char *args[BUFSIZE];
    int i, j, k;
    pid_t pid;

    while (1) {
        printf("$ ");
        fgets(buf, sizeof(buf), stdin);

        // Parse the command line into arguments
        i = 0;
        j = 0;
        while (buf[i] != '\n' && buf[i] != '\0') {
            if (buf[i] == ' ' || buf[i] == '\t') {
                args[j] = NULL;
                j++;
            } else {
                args[j] = &buf[i];
                while (buf[i] != ' ' && buf[i] != '\t' && buf[i] != '\n' && buf[i] != '\0') {
                    i++;
                }
                buf[i] = '\0';
                j++;
            }
            i++;
        }
        args[j] = NULL;

        // Execute the command
        if ((pid = fork()) == 0) {
            execvp(args[0], args);
            exit(EXIT_FAILURE);
        } else {
            waitpid(pid, &k, 0);
            if (WIFEXITED(k)) {
                printf("Child exited with status %d\n", WEXITSTATUS(k));
            } else {
                printf("Child terminated abnormally\n");
            }
        }
    }

    return 0;
}