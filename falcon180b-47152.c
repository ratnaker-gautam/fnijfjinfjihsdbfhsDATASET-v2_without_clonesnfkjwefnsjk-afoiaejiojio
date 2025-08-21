//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LEN 20
#define MAX_PROCESS_COMMAND_LEN 100
#define MAX_PROCESS_PID_LEN 10

typedef struct process {
    char name[MAX_PROCESS_NAME_LEN];
    char command[MAX_PROCESS_COMMAND_LEN];
    char pid[MAX_PROCESS_PID_LEN];
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char* name, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Too many processes!\n");
        return;
    }
    strcpy(processes[num_processes].name, name);
    strcpy(processes[num_processes].command, command);
    num_processes++;
}

void remove_process(int index) {
    if (index < 0 || index >= num_processes) {
        printf("Invalid process index!\n");
        return;
    }
    num_processes--;
    for (int i = index; i < num_processes; i++) {
        strcpy(processes[i].name, processes[i+1].name);
        strcpy(processes[i].command, processes[i+1].command);
        strcpy(processes[i].pid, processes[i+1].pid);
    }
}

void list_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%s)\n", processes[i].name, processes[i].command);
    }
}

int main() {
    add_process("Firefox", "firefox");
    add_process("Chrome", "chrome");
    add_process("Text Editor", "text-editor");

    list_processes();

    remove_process(1);

    list_processes();

    return 0;
}