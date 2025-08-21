//Falcon-180B DATASET v1.0 Category: System administration ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_BACKGROUND_PROCESSES 10
#define TIMEOUT_SECONDS 10

typedef struct {
    pid_t pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} Process;

int main(int argc, char *argv[]) {
    int num_processes = 0;
    Process processes[MAX_BACKGROUND_PROCESSES];

    while (num_processes < MAX_BACKGROUND_PROCESSES) {
        printf("Enter command to run in background (or type 'exit' to quit): ");
        fgets(processes[num_processes].command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(processes[num_processes].command, "exit") == 0) {
            break;
        }

        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == -1) {
            printf("Failed to fork process.\n");
            exit(1);
        } else if (processes[num_processes].pid == 0) {
            execlp("/bin/sh", "sh", "-c", processes[num_processes].command, NULL);
            exit(1);
        } else {
            num_processes++;
        }
    }

    while (num_processes > 0) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid == -1) {
            if (errno == ECHILD) {
                break;
            } else {
                printf("Failed to wait for process.\n");
                exit(1);
            }
        } else {
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    processes[i].status = status;
                    num_processes--;
                    break;
                }
            }
        }
    }

    return 0;
}