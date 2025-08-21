//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_PROCS 5

struct proc_struct {
    int pid;
    int priority;
    int burst_time;
    int wait_time;
    int turnaround_time;
};

void *runner(void *param);

int main() {
    srand(time(NULL));

    struct proc_struct procs[NUM_PROCS];

    for (int i = 0; i < NUM_PROCS; i++) {
        procs[i].pid = i + 1;
        procs[i].priority = rand() % 100 + 1;
        procs[i].burst_time = rand() % 50 + 1;
    }

    printf("Process ID\tPriority\tBurst Time\n");
    for (int i = 0; i < NUM_PROCS; i++) {
        printf("%d\t\t%d\t\t%d\n", procs[i].pid, procs[i].priority, procs[i].burst_time);
    }

    pthread_t threads[NUM_PROCS];

    for (int i = 0; i < NUM_PROCS; i++) {
        pthread_create(&threads[i], NULL, runner, &procs[i]);
    }

    for (int i = 0; i < NUM_PROCS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct proc_struct *proc = param;

    int quantum = 2;
    int time_slice = 0;

    while (time_slice < proc->burst_time) {
        printf("Process %d is running\n", proc->pid);
        fflush(stdout);
        time_slice += quantum;
        sleep(1);
    }

    proc->wait_time = time_slice - proc->burst_time;
    proc->turnaround_time = proc->wait_time + proc->burst_time;

    printf("Process %d has completed execution\n", proc->pid);
    fflush(stdout);

    return NULL;
}