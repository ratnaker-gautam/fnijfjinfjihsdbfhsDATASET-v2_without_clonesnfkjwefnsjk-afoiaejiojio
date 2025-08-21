//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESS_NAME_LENGTH 16
#define MAX_PROCESSES 100

typedef struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ppid;
    int status;
} process_t;

void print_processes(process_t *processes, int count) {
    printf("PID\tPPID\tStatus\tName\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%d\t%d\t%s\n", processes[i].pid, processes[i].ppid, processes[i].status, processes[i].name);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <process_name>\n", argv[0]);
        exit(1);
    }

    char command[MAX_COMMAND_LENGTH];
    snprintf(command, MAX_COMMAND_LENGTH, "ps ax | grep %s", argv[1]);

    FILE *pipe = popen(command, "r");
    if (!pipe) {
        fprintf(stderr, "Error: Failed to execute command.\n");
        exit(1);
    }

    process_t processes[MAX_PROCESSES];
    int count = 0;

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, pipe)!= NULL) {
        if (count >= MAX_PROCESSES) {
            break;
        }

        char *token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        int pid = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        int ppid = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        int status = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strncpy(processes[count].name, token, MAX_PROCESS_NAME_LENGTH);
        processes[count].pid = pid;
        processes[count].ppid = ppid;
        processes[count].status = status;

        count++;
    }

    pclose(pipe);

    print_processes(processes, count);

    return 0;
}