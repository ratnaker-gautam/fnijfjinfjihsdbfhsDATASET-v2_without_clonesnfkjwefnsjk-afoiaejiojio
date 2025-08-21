//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(pid_t pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char proc_file[20];
    sprintf(proc_file, "/proc/%d/cmdline", getpid());

    FILE* fp = fopen(proc_file, "r");
    if (fp == NULL) {
        printf("Error: Could not open %s.\n", proc_file);
        return 1;
    }

    char command[MAX_COMMAND_LENGTH];
    fgets(command, MAX_COMMAND_LENGTH, fp);
    fclose(fp);

    add_process(getpid(), command);

    while (1) {
        printf("Enter PID to add or remove (0 to exit): ");
        int pid;
        scanf("%d", &pid);

        if (pid == 0) {
            break;
        }

        if (pid > 0) {
            add_process(pid, NULL);
        } else {
            remove_process(-pid);
        }
    }

    print_processes();

    return 0;
}