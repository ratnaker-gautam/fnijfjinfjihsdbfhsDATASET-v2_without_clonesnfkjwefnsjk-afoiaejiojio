//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void add_process(process_t *processes, int count, char *command) {
    if (count >= MAX_PROCESSES) {
        printf("Error: Too many processes.\n");
        return;
    }

    strncpy(processes[count].command, command, MAX_COMMAND_LENGTH);
    processes[count].pid = fork();

    if (processes[count].pid == -1) {
        printf("Error: Fork failed.\n");
        exit(1);
    } else if (processes[count].pid == 0) {
        execlp(processes[count].command, processes[count].command, NULL);
        perror("execlp");
        exit(1);
    }
}

void remove_process(process_t *processes, int count, int pid) {
    int i;

    for (i = 0; i < count; i++) {
        if (processes[i].pid == pid) {
            waitpid(pid, &processes[i].status, WNOHANG);
            memset(&processes[i], 0, sizeof(process_t));
            return;
        }
    }
}

void list_processes(process_t *processes, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (processes[i].pid > 0) {
            printf("%d: %s\n", processes[i].pid, processes[i].command);
        }
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;
    char input[MAX_COMMAND_LENGTH];

    printf("Cyberpunk Task Scheduler\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            char *process_command = strtok(NULL, " ");
            if (process_command == NULL) {
                printf("Error: No process specified.\n");
                continue;
            }

            add_process(processes, count, process_command);
            count++;
        } else if (strcmp(command, "remove") == 0) {
            int pid;
            char *process_id_str = strtok(NULL, " ");
            if (process_id_str == NULL) {
                printf("Error: No process ID specified.\n");
                continue;
            }

            pid = atoi(process_id_str);
            remove_process(processes, count, pid);
        } else if (strcmp(command, "list") == 0) {
            list_processes(processes, count);
        } else {
            printf("Error: Unknown command.\n");
        }
    }

    return 0;
}