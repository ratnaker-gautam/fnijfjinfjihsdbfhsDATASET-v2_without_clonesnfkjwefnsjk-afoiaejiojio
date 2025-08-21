//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PROCESSES 50
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
} process_t;

void get_process_info(process_t* process_list, int num_processes) {
    FILE* fp;
    char line[MAX_PROCESS_NAME_LENGTH];
    char* token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_PROCESS_NAME_LENGTH, fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Name") == 0) {
            token = strtok(NULL, ":");
            if (token == NULL) {
                continue;
            }

            strncpy(process_list[num_processes-1].name, token, MAX_PROCESS_NAME_LENGTH);
        } else if (strcmp(token, "Pid") == 0) {
            token = strtok(NULL, ":");
            if (token == NULL) {
                continue;
            }

            process_list[num_processes-1].pid = atoi(token);
        }
    }

    fclose(fp);
}

void print_process_info(process_t* process_list, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", process_list[i].pid, process_list[i].name);
    }
}

int main() {
    process_t process_list[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        pid_t pid;
        int status;

        pid = fork();
        if (pid == -1) {
            printf("Fork failed\n");
            exit(1);
        } else if (pid == 0) {
            get_process_info(process_list, num_processes);
            exit(0);
        } else {
            waitpid(pid, &status, 0);
            if (WIFEXITED(status)) {
                get_process_info(process_list, num_processes);
            }
        }

        num_processes++;
    }

    print_process_info(process_list, num_processes);

    return 0;
}