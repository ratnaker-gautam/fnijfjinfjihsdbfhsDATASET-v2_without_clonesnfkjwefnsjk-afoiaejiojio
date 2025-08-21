//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    printf("Enter the number of processes to monitor: ");
    scanf("%d", &num_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("Enter process %d command: ", i+1);
        scanf("%s", processes[i].command);
        processes[i].pid = fork();

        if (processes[i].pid == -1) {
            printf("Error forking process %d\n", i+1);
            exit(1);
        } else if (processes[i].pid == 0) {
            execlp(processes[i].command, processes[i].command, NULL);
            exit(1);
        }
    }

    while (1) {
        for (int i = 0; i < num_processes; i++) {
            waitpid(processes[i].pid, NULL, WNOHANG);

            if (processes[i].pid == -1) {
                printf("Process %d terminated\n", i+1);
            }
        }

        sleep(1);
    }

    return 0;
}