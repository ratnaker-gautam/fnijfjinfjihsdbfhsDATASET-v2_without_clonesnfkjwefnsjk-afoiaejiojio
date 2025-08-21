//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PROCESSES 100
#define MAX_THREADS 10

struct process {
    int id;
    char name[20];
    int num_threads;
    pthread_t threads[MAX_THREADS];
};

struct process *processes[MAX_PROCESSES];
int num_processes = 0;

void *thread_func(void *arg) {
    struct process *process = arg;
    sleep(1);
    printf("Thread %d of process %d has started.\n", process->num_threads, process->id);
    return NULL;
}

int create_process(int id, char *name, int num_threads) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached.\n");
        return -1;
    }

    struct process *process = malloc(sizeof(struct process));
    if (process == NULL) {
        printf("Memory allocation failed.\n");
        return -1;
    }

    process->id = id;
    strcpy(process->name, name);
    process->num_threads = num_threads;
    num_processes++;

    processes[num_processes - 1] = process;

    return 0;
}

int create_thread(int process_id, int thread_id) {
    struct process *process = NULL;

    for (int i = 0; i < num_processes; i++) {
        if (processes[i]->id == process_id) {
            process = processes[i];
            break;
        }
    }

    if (process == NULL) {
        printf("Process not found.\n");
        return -1;
    }

    if (process->num_threads >= MAX_THREADS) {
        printf("Maximum number of threads reached for process %d.\n", process_id);
        return -1;
    }

    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, process);
    process->threads[process->num_threads++] = thread;

    return 0;
}

int main() {
    create_process(1, "Process 1", 3);
    create_process(2, "Process 2", 2);

    create_thread(1, 1);
    create_thread(1, 2);
    create_thread(1, 3);

    create_thread(2, 1);
    create_thread(2, 2);

    for (int i = 0; i < num_processes; i++) {
        printf("Process %d (%s) has %d threads.\n", processes[i]->id, processes[i]->name, processes[i]->num_threads);
    }

    return 0;
}