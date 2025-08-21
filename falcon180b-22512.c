//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_PROCESSES 1024

typedef struct {
    char name[16];
    int pid;
    float cpu_usage;
} process_t;

void read_processes(process_t* processes, int count) {
    FILE* fp;
    char line[1024];
    char* token;
    fp = fopen("/proc/stat", "r");
    if(fp == NULL) {
        printf("Error: could not open /proc/stat\n");
        exit(1);
    }
    fgets(line, sizeof(line), fp);
    fclose(fp);
    token = strtok(line, " ");
    while(token!= NULL) {
        if(count >= MAX_PROCESSES) {
            break;
        }
        if(strncmp(token, "cpu", 3) == 0) {
            processes[count].cpu_usage = atof(strtok(NULL, " "));
            processes[count].pid = atoi(strtok(NULL, " "));
            strncpy(processes[count].name, strtok(NULL, " "), sizeof(processes[count].name));
            count++;
        }
        token = strtok(NULL, " ");
    }
}

void print_processes(process_t* processes, int count) {
    for(int i=0; i<count; i++) {
        printf("%-16s %6d %6.2f%%\n", processes[i].name, processes[i].pid, processes[i].cpu_usage);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;
    while(count < MAX_PROCESSES) {
        read_processes(processes, count);
        usleep(100000);
    }
    print_processes(processes, count);
    return 0;
}