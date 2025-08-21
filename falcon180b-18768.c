//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int main() {
    int i, j, num_processes = 0;
    process_t processes[MAX_PROCESSES];
    char input_buffer[MAX_COMMAND_LENGTH];

    printf("Enter commands to run, one per line. Type 'q' to quit.\n");

    while (1) {
        memset(input_buffer, 0, MAX_COMMAND_LENGTH);
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input_buffer, "q") == 0) {
            break;
        }

        if (num_processes >= MAX_PROCESSES) {
            printf("Maximum number of processes reached.\n");
            continue;
        }

        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == 0) {
            strncpy(processes[num_processes].command, input_buffer, MAX_COMMAND_LENGTH);
            processes[num_processes].command[MAX_COMMAND_LENGTH - 1] = '\0';
            execlp("/bin/sh", "sh", "-c", processes[num_processes].command, NULL);
            perror("execlp");
            exit(EXIT_FAILURE);
        } else if (processes[num_processes].pid < 0) {
            printf("Error forking process.\n");
        } else {
            num_processes++;
        }
    }

    printf("\nPID\tCommand\n");
    for (i = 0; i < num_processes; i++) {
        for (j = 0; j < num_processes; j++) {
            if (processes[i].pid == processes[j].pid) {
                printf("%d\t%s\n", processes[i].pid, processes[i].command);
                break;
            }
        }
    }

    return 0;
}