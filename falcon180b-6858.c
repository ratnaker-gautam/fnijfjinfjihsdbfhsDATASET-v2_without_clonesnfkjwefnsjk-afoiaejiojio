//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (num_processes >= MAX_PROCESSES) {
            printf("Error: Too many processes\n");
            exit(1);
        }

        char *cmd = strtok(line, " ");
        if (cmd == NULL) {
            continue;
        }

        int pid = fork();
        if (pid == -1) {
            printf("Error: Fork failed\n");
            exit(1);
        } else if (pid == 0) {
            processes[num_processes].pid = getpid();
            strcpy(processes[num_processes].command, line);
            processes[num_processes].status = 0;

            execlp("sh", "sh", "-c", line, NULL);
            printf("Error: Exec failed\n");
            exit(1);
        } else {
            processes[num_processes].pid = pid;
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    while (num_processes > 0) {
        int status;
        waitpid(-1, &status, WNOHANG);

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].status == 0 && waitpid(processes[i].pid, &status, WNOHANG) == processes[i].pid) {
                processes[i].status = status;
            }
        }

        print_processes(processes, num_processes);
    }

    return 0;
}