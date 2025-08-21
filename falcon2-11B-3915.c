//Falcon2-11B DATASET v1.0 Category: Basic Unix-like Shell ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;
    pid_t pid;
    char buffer[1024];
    char command[1024];

    printf("$ ");

    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        ssize_t len = strlen(buffer);
        if (len == 0) {
            continue;
        }

        char *word;
        word = strtok(buffer, " ");
        while (word!= NULL) {
            if (strncmp(word, "exit", 4) == 0) {
                pid = fork();
                if (pid == 0) {
                    exit(0);
                } else if (pid > 0) {
                    waitpid(pid, &status, 0);
                }
                break;
            }

            strcpy(command, word);
            word = strtok(NULL, " ");
            if (word!= NULL) {
                strcat(command, " ");
                strcat(command, word);
            } else {
                break;
            }
        }

        if (strlen(command) > 0) {
            pid = fork();
            if (pid == 0) {
                execvp(command, &command);
                perror("execvp");
                exit(1);
            } else if (pid > 0) {
                waitpid(pid, &status, 0);
            }
        }
    }

    return 0;
}