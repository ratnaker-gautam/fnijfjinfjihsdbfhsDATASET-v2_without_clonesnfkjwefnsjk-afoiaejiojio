//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 256

struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
};

void *monitor_processes(void *arg) {
    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    char *token;
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Unable to open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        if (strcmp(token, "Name:") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                continue;
            }
            strncpy(processes[num_processes].command, token, MAX_COMMAND_LENGTH);
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(fp);

    while (1) {
        sleep(1);

        fp = fopen("/proc/self/status", "r");
        if (fp == NULL) {
            fprintf(stderr, "Error: Unable to open /proc/self/status\n");
            exit(1);
        }

        num_processes = 0;
        while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
            token = strtok(line, " ");
            if (token == NULL) {
                continue;
            }
            if (strcmp(token, "Name:") == 0) {
                token = strtok(NULL, " ");
                if (token == NULL) {
                    continue;
                }
                for (int i = 0; i < num_processes; i++) {
                    if (strcmp(processes[i].command, token) == 0) {
                        processes[i].pid = getpid();
                        break;
                    }
                }
                if (num_processes < MAX_PROCESSES) {
                    strncpy(processes[num_processes].command, token, MAX_COMMAND_LENGTH);
                    processes[num_processes].pid = getpid();
                    num_processes++;
                }
            }
        }

        fclose(fp);

        for (int i = 0; i < num_processes; i++) {
            printf("%d: %s\n", processes[i].pid, processes[i].command);
        }
    }

    return NULL;
}

int main() {
    pthread_t thread_id;

    if (pthread_create(&thread_id, NULL, monitor_processes, NULL)!= 0) {
        fprintf(stderr, "Error: Unable to create thread\n");
        exit(1);
    }

    while (1) {
        sleep(1);
    }

    return 0;
}