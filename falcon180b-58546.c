//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 64

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        return;
    }
    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    num_processes++;
}

int main() {
    int num_children = 0;
    int status;
    pid_t childpid;

    while (1) {
        printf("Enter command: ");
        fflush(stdout);
        char command[1024];
        fgets(command, sizeof(command), stdin);
        char* args[256];
        int num_args = 0;
        char* arg = strtok(command, " ");
        while (arg!= NULL) {
            args[num_args++] = arg;
            arg = strtok(NULL, " ");
        }
        if (num_args == 0) {
            continue;
        }
        if (strcmp(args[0], "exit") == 0) {
            break;
        }
        childpid = fork();
        if (childpid == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else if (childpid < 0) {
            perror("fork");
        } else {
            add_process(childpid, args[0]);
            num_children++;
        }
    }

    while (num_children > 0) {
        childpid = waitpid(-1, &status, WNOHANG);
        if (childpid == -1) {
            perror("waitpid");
        } else if (childpid > 0) {
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == childpid) {
                    processes[i].pid = 0;
                    break;
                }
            }
            num_children--;
        }
    }

    return 0;
}