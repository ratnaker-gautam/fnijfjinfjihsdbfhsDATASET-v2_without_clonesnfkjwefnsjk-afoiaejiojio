//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMANDS 50

struct process {
    int pid;
    char name[20];
    int status;
};

struct command {
    char command[MAX_COMMANDS];
    int pid;
};

void display_processes(struct process *processes, int num_processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

void display_commands(struct command *commands, int num_commands) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%d\t%s\n", commands[i].pid, commands[i].command);
    }
}

int main() {
    int num_processes = 0;
    int num_commands = 0;
    struct process processes[MAX_PROCESSES];
    struct command commands[MAX_COMMANDS];

    FILE *fp;
    char line[100];

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].name, line + 6);
        } else if (strncmp(line, "State:", 6) == 0) {
            processes[num_processes].status = atoi(line + 7);
            num_processes++;
        }
    }

    fclose(fp);

    while (1) {
        printf("Enter command: ");
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "process", 7) == 0) {
            display_processes(processes, num_processes);
        } else if (strncmp(line, "command", 7) == 0) {
            display_commands(commands, num_commands);
        } else if (strncmp(line, "exit", 4) == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}