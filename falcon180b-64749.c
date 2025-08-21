//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_SIZE 50
#define MAX_PROCESS_COMMAND_SIZE 200
#define MAX_PROCESS_PID_SIZE 20

typedef struct {
    char name[MAX_PROCESS_NAME_SIZE];
    char command[MAX_PROCESS_COMMAND_SIZE];
    char pid[MAX_PROCESS_PID_SIZE];
} Process;

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *fp;
    char line[MAX_PROCESS_COMMAND_SIZE];
    char *token;
    char *delim = " ";

    fp = popen("ps -A -o command", "r");

    if (fp == NULL) {
        printf("Error: Failed to run ps command.\n");
        return 1;
    }

    while (fgets(line, MAX_PROCESS_COMMAND_SIZE, fp)!= NULL) {
        token = strtok(line, delim);
        if (token!= NULL) {
            strcpy(processes[num_processes].command, token);
            num_processes++;
        }
    }

    pclose(fp);

    for (int i = 0; i < num_processes; i++) {
        sprintf(processes[i].pid, "%d", i + 1);
        strcpy(processes[i].name, "Process");
    }

    printf("Process ID\tProcess Name\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t%s\t%s\n", processes[i].pid, processes[i].name, processes[i].command);
    }

    return 0;
}