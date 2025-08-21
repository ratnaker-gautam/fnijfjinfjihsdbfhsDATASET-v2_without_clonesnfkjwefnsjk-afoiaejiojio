//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100

struct process {
    int pid;
    char name[64];
    int status;
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void read_processes() {
    char filename[64] = "/proc/self/task/";
    int i = 0;

    while (i < MAX_PROCESSES) {
        FILE *fp;
        sprintf(filename + strlen(filename), "%d", i);
        fp = fopen(filename, "r");
        if (fp == NULL) {
            break;
        }
        char line[128];
        fgets(line, sizeof(line), fp);
        fclose(fp);
        processes[i].pid = atoi(line);
        strcpy(processes[i].name, "");
        num_processes++;
        i++;
    }
}

void update_processes() {
    char filename[64] = "/proc/self/task/";
    int i = 0;

    while (i < MAX_PROCESSES && num_processes > 0) {
        FILE *fp;
        sprintf(filename + strlen(filename), "%d", processes[i].pid);
        fp = fopen(filename, "r");
        if (fp == NULL) {
            num_processes--;
            memmove(&processes[i], &processes[num_processes], sizeof(struct process) * (MAX_PROCESSES - num_processes));
            i--;
        } else {
            char line[128];
            fgets(line, sizeof(line), fp);
            fclose(fp);
            strcpy(processes[i].name, line);
        }
        i++;
    }
}

void print_processes() {
    int i = 0;

    while (i < num_processes) {
        printf("%d %s\n", processes[i].pid, processes[i].name);
        i++;
    }
}

int main() {
    read_processes();
    while (1) {
        update_processes();
        print_processes();
        sleep(1);
    }

    return 0;
}