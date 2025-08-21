//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define NR_TASKS 5
#define STACK_SIZE (1024 * 1024)
#define PRIORITY_RANGE 100
#define INIT_PRIORITY 50

typedef struct task_struct {
    int pid;
    int priority;
    int stack[STACK_SIZE];
    int stack_size;
    int status;
} task_t;

task_t tasks[NR_TASKS];

void init_task(int i, int priority) {
    tasks[i].pid = -1;
    tasks[i].priority = priority;
    tasks[i].stack_size = 0;
    tasks[i].status = 0;
}

int create_task(int priority) {
    int i;
    for (i = 0; i < NR_TASKS; i++) {
        if (tasks[i].pid == -1) {
            tasks[i].pid = fork();
            if (tasks[i].pid == 0) {
                tasks[i].priority = priority;
                tasks[i].stack_size = 0;
                tasks[i].status = 0;
                break;
            } else {
                return i;
            }
        }
    }
    return -1;
}

int schedule() {
    int i, max_prio = -1, max_idx = -1;
    for (i = 0; i < NR_TASKS; i++) {
        if (tasks[i].pid!= -1 && tasks[i].status == 0) {
            if (max_prio == -1 || tasks[i].priority > max_prio) {
                max_prio = tasks[i].priority;
                max_idx = i;
            }
        }
    }
    if (max_idx!= -1) {
        tasks[max_idx].status = 1;
        return max_idx;
    }
    return -1;
}

void context_switch(int from, int to) {
    printf("Context switch from task %d to task %d\n", from, to);
}

int main() {
    int i;
    for (i = 0; i < NR_TASKS; i++) {
        init_task(i, INIT_PRIORITY + i * PRIORITY_RANGE);
    }
    while (1) {
        int idx = schedule();
        if (idx!= -1) {
            printf("Scheduled task %d\n", idx);
            context_switch(-1, idx);
        }
        sleep(1);
    }
    return 0;
}