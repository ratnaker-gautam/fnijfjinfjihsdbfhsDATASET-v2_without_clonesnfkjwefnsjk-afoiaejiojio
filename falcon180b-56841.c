//Falcon-180B DATASET v1.0 Category: System administration ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_LINE 1024

void sigchld_handler(int signum) {
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    signal(SIGCHLD, sigchld_handler);
    pid_t pid;
    int status;
    char input_buffer[MAX_LINE];
    char *args[MAX_LINE/2];
    int i = 0;

    while(1) {
        printf("Enter command: ");
        if(fgets(input_buffer, MAX_LINE, stdin) == NULL) {
            printf("Error: Input too long.\n");
            continue;
        }

        args[i] = strtok(input_buffer, " ");
        while(args[i]!= NULL) {
            i++;
            if(i >= MAX_LINE/2) {
                printf("Error: Too many arguments.\n");
                return 1;
            }
            args[i] = strtok(NULL, " ");
        }

        pid = fork();
        if(pid == -1) {
            printf("Error: Fork failed.\n");
            return 1;
        } else if(pid == 0) {
            execvp(args[0], args);
            printf("Error: %s not found.\n", args[0]);
            return 1;
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}