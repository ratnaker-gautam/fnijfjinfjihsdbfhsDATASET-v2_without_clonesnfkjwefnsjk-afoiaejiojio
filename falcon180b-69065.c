//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>

#define NR_TASKS 5
#define STACK_SIZE (1024 * 1024)

struct task_struct {
    int pid;
    char name[16];
    int priority;
    int time_slice;
    int remaining_time;
    int total_time;
    int wait_time;
    int turnaround_time;
};

void init_task(struct task_struct *task, int priority)
{
    task->pid = 0;
    sprintf(task->name, "task_%d", task->pid);
    task->priority = priority;
    task->time_slice = 100;
    task->remaining_time = 0;
    task->total_time = 0;
    task->wait_time = 0;
    task->turnaround_time = 0;
}

void print_tasks(struct task_struct tasks[])
{
    int i;
    for (i = 0; i < NR_TASKS; i++) {
        printf("%d %s\n", tasks[i].pid, tasks[i].name);
    }
}

int main()
{
    struct task_struct tasks[NR_TASKS];
    int i;

    for (i = 0; i < NR_TASKS; i++) {
        init_task(&tasks[i], i * 10);
    }

    while (1) {
        print_tasks(tasks);
        sleep(1);
    }

    return 0;
}