//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_PROCESSES 1024

struct process_info {
    int pid;
    char name[32];
    int mem_usage;
};

void get_process_info(struct process_info *processes, int count) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= count) {
            break;
        }

        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, " ");
            processes[i].mem_usage = atoi(token);
        } else if (strcmp(token, "Name") == 0) {
            strcpy(processes[i].name, strtok(NULL, "\n"));
        }

        i++;
    }

    fclose(fp);
}

void print_process_info(struct process_info *processes, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%d) %s - %d KB\n", i+1, processes[i].name, processes[i].mem_usage);
    }
}

int main() {
    int num_processes = 0;
    struct process_info processes[MAX_PROCESSES];
    int i;

    printf("Sherlock Holmes' RAM Usage Monitor\n");
    printf("------------------------------------\n");

    for (i = 0; i < MAX_PROCESSES; i++) {
        if (getpid()!= i) {
            processes[num_processes].pid = i;
            get_process_info(processes, num_processes);
            num_processes++;
        }
    }

    printf("\n");
    print_process_info(processes, num_processes);

    return 0;
}