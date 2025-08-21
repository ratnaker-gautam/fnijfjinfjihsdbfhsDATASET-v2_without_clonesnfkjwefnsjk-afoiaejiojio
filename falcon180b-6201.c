//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sched.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 10

typedef struct {
    int pid;
    int priority;
    int time_slice;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;
int current_task = 0;
int time_slice_counter = 0;

void add_task(int pid, int priority) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Too many tasks\n");
        return;
    }

    tasks[num_tasks].pid = pid;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].time_slice = 0;

    num_tasks++;
}

void run_task(int task_id) {
    task_t *task = &tasks[task_id];
    int pid = task->pid;
    int priority = task->priority;

    setpriority(PRIO_PROCESS, pid, priority);
    int status;
    wait(&status);

    if (WIFEXITED(status)) {
        printf("Task %d exited with status %d\n", task_id, WEXITSTATUS(status));
    } else {
        printf("Task %d terminated abnormally\n", task_id);
    }

    current_task = (current_task + 1) % num_tasks;
}

void time_slice() {
    task_t *current_task_ptr = &tasks[current_task];

    current_task_ptr->time_slice++;

    if (current_task_ptr->time_slice >= MAX_PRIORITY) {
        run_task(current_task);
    }
}

void signal_handler(int signum) {
    if (signum == SIGALRM) {
        time_slice();
        alarm(1);
    }
}

int main() {
    int i;

    printf("Linus Torvalds' Task Scheduler\n");

    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].pid = -1;
        tasks[i].priority = -1;
        tasks[i].time_slice = 0;
    }

    add_task(getpid(), 10);

    signal(SIGALRM, signal_handler);
    alarm(1);

    while (1) {
        run_task(current_task);
    }

    return 0;
}