//Falcon-180B DATASET v1.0 Category: System administration ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

#define MAX_COMMAND_LENGTH 1024
#define DELAY 5

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // do nothing
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    char input_buffer[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            continue;
        } else if (pid == 0) {
            if (execvp(command, &command) == -1) {
                perror("execvp");
                exit(1);
            }
        } else {
            int status;
            waitpid(pid, &status, WUNTRACED);
        }
    }

    return 0;
}