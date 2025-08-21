//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <dirent.h>
#include <errno.h>
#include <sys/sysinfo.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 100

typedef struct process {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int status;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name) {
    if(num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME_LENGTH-1);
    process->name[MAX_PROCESS_NAME_LENGTH-1] = '\0';
    process->status = 0;

    num_processes++;
}

void remove_process(int pid) {
    for(int i=0; i<num_processes; i++) {
        if(processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], sizeof(process_t)*(num_processes-i-1));
            num_processes--;
            return;
        }
    }
}

void update_process(int pid, int status) {
    for(int i=0; i<num_processes; i++) {
        if(processes[i].pid == pid) {
            processes[i].status = status;
            return;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for(int i=0; i<num_processes; i++) {
        printf("%d - %s - %s\n", processes[i].pid, processes[i].name, processes[i].status? "Running" : "Not Running");
    }
}

int main() {
    int num_running_processes = 0;

    while(1) {
        print_processes();

        if(num_running_processes == num_processes) {
            printf("\nAll processes are running.\n");
        } else {
            printf("\n%d out of %d processes are running.\n", num_running_processes, num_processes);
        }

        sleep(1);
    }

    return 0;
}