//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100

struct process {
    char name[50];
    int priority;
    int time_slice;
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void add_process(char* name, int priority, int time_slice) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, 50);
    processes[num_processes].priority = priority;
    processes[num_processes].time_slice = time_slice;

    num_processes++;
}

int compare_priority(const void* a, const void* b) {
    struct process* process_a = (struct process*)a;
    struct process* process_b = (struct process*)b;

    if (process_a->priority > process_b->priority) {
        return -1;
    } else if (process_a->priority < process_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

void* run_process(void* arg) {
    struct process* process = (struct process*)arg;

    while (1) {
        sleep(process->time_slice);
        printf("Process %s is running...\n", process->name);
    }

    return NULL;
}

int main() {
    add_process("Process 1", 5, 10);
    add_process("Process 2", 3, 5);
    add_process("Process 3", 7, 15);

    qsort(processes, num_processes, sizeof(struct process), compare_priority);

    int i;
    for (i = 0; i < num_processes; i++) {
        pthread_t thread_id;
        int ret = pthread_create(&thread_id, NULL, run_process, &processes[i]);

        if (ret!= 0) {
            printf("Error: Unable to create thread, %d\n", ret);
            exit(-1);
        }

        printf("Process %s started.\n", processes[i].name);
    }

    while (1) {
        sleep(1);
    }

    return 0;
}