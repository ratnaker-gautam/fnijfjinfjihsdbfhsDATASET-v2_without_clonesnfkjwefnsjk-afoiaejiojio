//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024

struct process {
    int pid;
    char name[16];
    int status;
};

void print_processes(struct process processes[], int num_processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    struct process processes[100];
    int num_processes = 0;
    int status;

    while (1) {
        printf("Enter a command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "list") == 0) {
            print_processes(processes, num_processes);
        } else if (strcmp(command, "start") == 0) {
            char *process_name = strtok(NULL, " ");
            if (process_name == NULL) {
                printf("Invalid process name.\n");
                continue;
            }

            int pid = fork();
            if (pid == -1) {
                printf("Failed to fork.\n");
                continue;
            } else if (pid == 0) {
                execlp(process_name, process_name, NULL);
                exit(1);
            }

            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].name, process_name, 15);
            processes[num_processes].status = 0;
            num_processes++;
        } else if (strcmp(command, "stop") == 0) {
            int pid_to_stop;
            if (sscanf(input_buffer, "stop %d", &pid_to_stop)!= 1) {
                printf("Invalid PID.\n");
                continue;
            }

            kill(pid_to_stop, SIGTERM);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}