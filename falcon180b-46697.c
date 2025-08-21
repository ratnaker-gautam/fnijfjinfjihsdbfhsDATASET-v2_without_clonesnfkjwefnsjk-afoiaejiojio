//Falcon-180B DATASET v1.0 Category: System administration ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 100

typedef struct {
    int pid;
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    processes[num_processes].status = -1;
    num_processes++;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = -1;
            break;
        }
    }
}

void list_processes() {
    int i;

    printf("Process ID  Status\n");
    for (i = 0; i < num_processes; i++) {
        if (processes[i].status!= -1) {
            printf("%d  Running\n", processes[i].pid);
        } else {
            printf("%d  Terminated\n", processes[i].pid);
        }
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(command, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            list_processes();
        } else if (strcmp(token, "exit") == 0) {
            break;
        } else {
            int pid = fork();

            if (pid == 0) {
                execlp(token, token, NULL);
                exit(1);
            } else if (pid < 0) {
                printf("Error: Fork failed.\n");
            } else {
                add_process(pid);
            }
        }
    }

    return 0;
}