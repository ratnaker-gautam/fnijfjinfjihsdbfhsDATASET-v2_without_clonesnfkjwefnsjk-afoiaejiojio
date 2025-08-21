//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <signal.h>

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    char name[32];
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void signal_handler(int signum) {
    if (signum == SIGCHLD) {
        while (waitpid(-1, NULL, WNOHANG) > 0) {
            int i;
            for (i = 0; i < num_processes; i++) {
                if (processes[i].pid == -1) {
                    break;
                }
            }
            if (i == num_processes) {
                fprintf(stderr, "Too many processes\n");
                exit(1);
            }
            processes[i].pid = -1;
            num_processes--;
        }
    }
}

void init_signal_handler() {
    signal(SIGCHLD, signal_handler);
}

int is_process_running(int pid) {
    if (kill(pid, 0) == -1 && errno == ESRCH) {
        return 0;
    }
    return 1;
}

void add_process(int pid, char* name) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == -1) {
            break;
        }
    }
    if (i == num_processes) {
        fprintf(stderr, "Too many processes\n");
        exit(1);
    }
    processes[i].pid = pid;
    strncpy(processes[i].name, name, sizeof(processes[i].name));
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].pid = -1;
            num_processes--;
            return;
        }
    }
}

void print_processes() {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid!= -1) {
            printf("%d %s\n", processes[i].pid, processes[i].name);
        }
    }
}

int main() {
    init_signal_handler();
    while (1) {
        print_processes();
        sleep(1);
    }
    return 0;
}