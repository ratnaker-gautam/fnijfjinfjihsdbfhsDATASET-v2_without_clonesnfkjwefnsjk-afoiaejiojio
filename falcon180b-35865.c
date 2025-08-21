//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LEN 100

struct process {
    int pid;
    char command[MAX_COMMAND_LEN];
    int status;
};

void monitor_processes(struct process *processes) {
    while(1) {
        printf("\n");
        printf("PID\tCOMMAND\tSTATUS\n");
        printf("----------------------------------------\n");
        for(int i=0; i<MAX_PROCESSES; i++) {
            if(processes[i].pid == 0) {
                break;
            }
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
        }
        sleep(1);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    while(1) {
        printf("\nEnter command to run (or type 'exit' to quit): ");
        char command[MAX_COMMAND_LEN];
        fgets(command, MAX_COMMAND_LEN, stdin);
        if(strcmp(command, "exit") == 0) {
            break;
        }
        int pid = fork();
        if(pid == -1) {
            printf("Error forking process.\n");
        } else if(pid == 0) {
            strcpy(processes[num_processes].command, command);
            processes[num_processes].pid = getpid();
            processes[num_processes].status = 1;
            num_processes++;
            system(command);
            exit(0);
        } else {
            processes[num_processes].pid = pid;
            processes[num_processes].command[0] = '\0';
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    monitor_processes(processes);

    return 0;
}