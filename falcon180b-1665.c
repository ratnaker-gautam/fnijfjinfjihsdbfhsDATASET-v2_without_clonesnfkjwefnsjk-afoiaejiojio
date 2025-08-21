//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int get_num_processes() {
    char buffer[1024];
    FILE *processes_file = fopen("/proc/self/task", "r");
    if (processes_file == NULL) {
        return 0;
    }

    int num_processes = 0;
    while (fgets(buffer, sizeof(buffer), processes_file)!= NULL) {
        num_processes++;
    }

    fclose(processes_file);
    return num_processes;
}

void get_process_info(int pid, char *command) {
    char path[1024];
    snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);

    FILE *cmdline_file = fopen(path, "r");
    if (cmdline_file!= NULL) {
        fgets(command, MAX_COMMAND_LENGTH, cmdline_file);
        fclose(cmdline_file);
    } else {
        strcpy(command, "Unknown");
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = get_num_processes();

    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        int pid = i + 1;
        char command[MAX_COMMAND_LENGTH];
        get_process_info(pid, command);

        processes[i].pid = pid;
        strcpy(processes[i].command, command);
    }

    print_processes(processes, num_processes);

    return 0;
}