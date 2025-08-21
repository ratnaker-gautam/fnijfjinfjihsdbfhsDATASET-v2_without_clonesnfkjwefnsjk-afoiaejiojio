//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50
#define MAX_PROCESS_ID_LENGTH 10

struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int id;
    int status;
};

struct process *processes;
int num_processes;

void add_process(char *name, int id) {
    processes[num_processes].name[0] = '\0';
    strncat(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH - 1);
    processes[num_processes].id = id;
    processes[num_processes].status = 0;
    num_processes++;
}

void remove_process(int id) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].id == id) {
            processes[i].status = 1;
            break;
        }
    }
}

void update_processes() {
    int i;
    char command[100];
    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            sprintf(command, "ps -p %d -o name=", processes[i].id);
            FILE *pipe = popen(command, "r");
            if (pipe!= NULL) {
                fgets(processes[i].name, MAX_PROCESS_NAME_LENGTH, pipe);
                pclose(pipe);
            }
        }
    }
}

void print_processes() {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            printf("%s (%d)\n", processes[i].name, processes[i].id);
        }
    }
}

int main() {
    processes = malloc(MAX_PROCESSES * sizeof(struct process));
    num_processes = 0;

    while (1) {
        print_processes();
        update_processes();
        sleep(5);
    }

    return 0;
}