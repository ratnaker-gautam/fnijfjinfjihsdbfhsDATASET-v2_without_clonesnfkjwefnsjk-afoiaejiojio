//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d, Command: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to search for processes or type 'exit' to quit:\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        FILE *fp;
        char line[MAX_COMMAND_LENGTH];
        fp = popen(command, "r");
        if (fp == NULL) {
            printf("Error executing command.\n");
            continue;
        }

        while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
            int pid = atoi(line);
            if (pid > 0) {
                if (num_processes >= MAX_PROCESSES) {
                    printf("Maximum number of processes reached.\n");
                    break;
                }

                processes[num_processes].pid = pid;
                processes[num_processes].command[0] = '\0';

                char path[MAX_COMMAND_LENGTH];
                sprintf(path, "/proc/%d/cmdline", pid);

                int fd = open(path, O_RDONLY);
                if (fd >= 0) {
                    ssize_t bytes_read = read(fd, processes[num_processes].command, MAX_COMMAND_LENGTH - 1);
                    if (bytes_read > 0) {
                        processes[num_processes].command[bytes_read] = '\0';
                    } else {
                        strcpy(processes[num_processes].command, "Unknown");
                    }

                    close(fd);
                } else {
                    strcpy(processes[num_processes].command, "Unknown");
                }

                num_processes++;
            }
        }

        pclose(fp);
    }

    print_processes(processes, num_processes);

    return 0;
}