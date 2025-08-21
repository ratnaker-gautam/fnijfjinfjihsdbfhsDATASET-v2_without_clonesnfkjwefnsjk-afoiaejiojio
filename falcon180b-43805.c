//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX 100

struct process {
    int pid;
    char name[MAX];
    int status;
};

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tName\tStatus\n");
    for(int i=0; i<num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int get_processes(struct process *processes, int max_processes) {
    FILE *fp;
    char line[MAX];
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if(fp == NULL) {
        printf("Error: Unable to open /proc/self/status\n");
        return -1;
    }

    while(fgets(line, MAX, fp)!= NULL) {
        if(strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].name, line+6);
        }
        else if(strncmp(line, "State:", 6) == 0) {
            processes[num_processes].status = atoi(line+7);
        }
        else if(strncmp(line, "Pid:", 4) == 0) {
            processes[num_processes].pid = atoi(line+5);
            num_processes++;
        }
    }

    fclose(fp);
    return num_processes;
}

int main() {
    struct process processes[MAX];
    int num_processes;

    num_processes = get_processes(processes, MAX);
    if(num_processes < 0) {
        return -1;
    }

    print_processes(processes, num_processes);

    return 0;
}