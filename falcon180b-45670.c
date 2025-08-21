//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX 100

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *param);

int main() {
    int i;
    struct process proc_table[MAX];
    pthread_t thread_id[MAX];
    int priority[MAX];

    for (i = 0; i < MAX; i++) {
        proc_table[i].id = i + 1;
        proc_table[i].burst_time = rand() % 51 + 1;
        proc_table[i].waiting_time = 0;
        proc_table[i].turnaround_time = 0;
    }

    for (i = 0; i < MAX; i++) {
        pthread_create(&thread_id[i], NULL, runner, (void *)&proc_table[i]);
        priority[i] = rand() % 101;
    }

    for (i = 0; i < MAX; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct process *proc = (struct process *)param;
    int i, sum = 0;

    printf("Process %d arrived\n", proc->id);

    for (i = 0; i < 5; i++) {
        printf("Process %d is running\n", proc->id);
        sum += proc->burst_time;
        if (sum >= 50)
            break;
    }

    proc->turnaround_time = sum;
    proc->waiting_time = proc->turnaround_time - proc->burst_time;

    printf("Process %d completed execution\n", proc->id);
}