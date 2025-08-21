//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <signal.h>

#define MAX_PROCESSES 100

typedef struct process {
    int pid;
    char name[16];
    int status;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == -1) {
                processes[i].pid = waitpid(-1, &processes[i].status, WNOHANG);
                if (processes[i].pid == -1) {
                    processes[i].pid = -1;
                }
                break;
            }
        }
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    printf("PID\tName\tStatus\n");

    while (1) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid == -1) {
                break;
            }
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
        }
        sleep(1);
    }

    return 0;
}