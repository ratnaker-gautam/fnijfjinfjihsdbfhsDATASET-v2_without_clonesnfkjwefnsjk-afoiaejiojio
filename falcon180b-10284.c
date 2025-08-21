//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = pid;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], sizeof(Process) * (num_processes - i - 1));
            num_processes--;
            return;
        }
    }
}

void list_processes() {
    if (num_processes == 0) {
        printf("No processes found.\n");
        return;
    }

    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].name);
    }
}

int main() {
    char input[100];
    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);

        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "list") == 0) {
            list_processes();
        } else if (strcmp(command, "add") == 0) {
            char* pid_str = strtok(NULL, " ");
            int pid = atoi(pid_str);
            char* name_str = strtok(NULL, " ");
            add_process(pid, name_str);
        } else if (strcmp(command, "remove") == 0) {
            char* pid_str = strtok(NULL, " ");
            int pid = atoi(pid_str);
            remove_process(pid);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}