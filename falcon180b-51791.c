//Falcon-180B DATASET v1.0 Category: System administration ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_SIZE 100

struct process {
    char name[MAX_SIZE];
    int pid;
    int status;
};

void main() {
    int num_processes, i;
    struct process *processes;

    printf("Enter the number of processes: ");
    scanf("%d", &num_processes);

    processes = (struct process*) malloc(num_processes * sizeof(struct process));

    for(i=0; i<num_processes; i++) {
        printf("Enter the name of process %d: ", i+1);
        scanf("%s", processes[i].name);
        processes[i].pid = fork();
        if(processes[i].pid == 0) {
            // Child process
            execlp("ls", "ls", NULL);
            exit(1);
        }
        else if(processes[i].pid < 0) {
            // Error forking process
            printf("Error forking process %s\n", processes[i].name);
            exit(1);
        }
        else {
            // Parent process
            waitpid(processes[i].pid, &processes[i].status, WUNTRACED);
        }
    }

    for(i=0; i<num_processes; i++) {
        if(processes[i].pid > 0) {
            printf("Process %s has PID %d and status %d\n", processes[i].name, processes[i].pid, processes[i].status);
        }
    }

    free(processes);
}