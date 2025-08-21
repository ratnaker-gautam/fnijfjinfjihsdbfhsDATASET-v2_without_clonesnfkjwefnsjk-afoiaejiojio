//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: enthusiastic
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_NAME_LEN 16
#define MAX_MEM_USAGE 8
#define PROC_TABLE_SIZE 10

struct process {
    pid_t pid;
    char name[MAX_NAME_LEN];
    int mem_usage;
};

int main() {
    struct process proc[PROC_TABLE_SIZE];
    int i, pid, count = 0;
    char buf[100];

    // Get current processes
    for (i = 0; i < PROC_TABLE_SIZE; i++) {
        proc[i].pid = -1;
    }
    while (1) {
        pid = fork();
        if (pid == 0) {
            char command[50];
            scanf("%s", command);
            if (strcmp(command, "exit") == 0) {
                exit(0);
            }
            if (strcmp(command, "kill") == 0) {
                pid = atoi(command + 5);
                if (kill(pid, SIGKILL) == 0) {
                    printf("Process %d killed.\n", pid);
                } else {
                    printf("Failed to kill process %d.\n", pid);
                }
            }
        } else if (pid > 0) {
            waitpid(pid, NULL, 0);
            count++;
        } else {
            printf("Failed to fork.\n");
        }
    }
}