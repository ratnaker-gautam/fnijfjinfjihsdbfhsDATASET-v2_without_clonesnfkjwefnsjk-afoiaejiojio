//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int is_running;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void *monitor_processes(void *arg) {
    while (1) {
        sleep(1);
        for (int i = 0; i < num_processes; i++) {
            if (!processes[i].is_running) {
                processes[i].is_running = 1;
                kill(processes[i].pid, SIGCONT);
            }
        }
    }
    return NULL;
}

void add_process(pid_t pid, char *name) {
    for (int i = 0; i < num_processes; i++) {
        if (!processes[i].pid) {
            strcpy(processes[i].name, name);
            processes[i].pid = pid;
            processes[i].is_running = 1;
            num_processes++;
            break;
        }
    }
}

void remove_process(pid_t pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            processes[i].is_running = 0;
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid) {
            if (processes[i].is_running) {
                printf("%d\t%s\tRunning\n", processes[i].pid, processes[i].name);
            } else {
                printf("%d\t%s\tStopped\n", processes[i].pid, processes[i].name);
            }
        }
    }
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, monitor_processes, NULL);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}