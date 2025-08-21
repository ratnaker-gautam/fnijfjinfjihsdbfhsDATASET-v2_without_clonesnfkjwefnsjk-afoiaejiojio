//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_PROCESSES 1024
#define MAX_NAME_LENGTH 32
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char name[MAX_NAME_LENGTH];
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d %s %s %d\n", processes[i].pid, processes[i].name, processes[i].command, processes[i].status);
    }
}

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];
    char input_buffer[MAX_LINE];

    while (fgets(input_buffer, MAX_LINE, stdin)!= NULL) {
        char *token = strtok(input_buffer, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            system("ps -aux");
        } else if (strcmp(token, "kill") == 0) {
            token = strtok(NULL, " ");
            int pid = atoi(token);
            kill(pid, SIGKILL);
        } else if (strcmp(token, "status") == 0) {
            token = strtok(NULL, " ");
            int pid = atoi(token);
            waitpid(pid, NULL, WNOHANG);
        }
    }

    return 0;
}