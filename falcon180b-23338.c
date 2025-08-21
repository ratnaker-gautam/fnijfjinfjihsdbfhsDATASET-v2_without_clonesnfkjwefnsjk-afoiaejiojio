//Falcon-180B DATASET v1.0 Category: System administration ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_SIZE 1024
#define MAX_PROCESSES 50

typedef struct {
    int pid;
    char name[MAX_SIZE];
    int memory_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name, int memory_usage) {
    processes[num_processes].pid = pid;
    strcpy(processes[num_processes].name, name);
    processes[num_processes].memory_usage = memory_usage;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    int i;
    printf("Processes:\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d: %s (%d KB)\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    char buffer[MAX_SIZE];
    FILE* fp;
    char line[MAX_SIZE];
    char* token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_SIZE, fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "Name") == 0) {
            token = strtok(NULL, ":");
            strcpy(buffer, token);
        } else if (token!= NULL && strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, ":");
            int memory_usage = atoi(token) / 1024;
            add_process(getpid(), buffer, memory_usage);
        }
    }

    fclose(fp);

    print_processes();

    return 0;
}