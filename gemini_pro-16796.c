//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct task {
    int id;
    int delay;
    void (*func)(void*);
    void *arg;
    struct task *next;
};

struct scheduler {
    struct task *head;
    struct task *tail;
};

static struct scheduler scheduler;

void init_scheduler(void) {
    scheduler.head = NULL;
    scheduler.tail = NULL;
}

int add_task(int delay, void (*func)(void*), void *arg) {
    struct task *new_task = malloc(sizeof(struct task));
    if (!new_task) {
        return -1;
    }

    new_task->id = rand();
    new_task->delay = delay;
    new_task->func = func;
    new_task->arg = arg;
    new_task->next = NULL;

    if (!scheduler.head) {
        scheduler.head = new_task;
    } else {
        scheduler.tail->next = new_task;
    }

    scheduler.tail = new_task;

    return new_task->id;
}

void run_scheduler(void) {
    while (scheduler.head) {
        struct task *current_task = scheduler.head;
        scheduler.head = current_task->next;

        if (current_task->delay > 0) {
            usleep(current_task->delay * 1000);
        }

        current_task->func(current_task->arg);

        free(current_task);
    }
}

void print_task(void *arg) {
    printf("Task %d executed\n", (int)arg);
}

int main(void) {
    init_scheduler();

    add_task(1000, print_task, NULL);
    add_task(2000, print_task, NULL);
    add_task(3000, print_task, NULL);

    run_scheduler();

    return 0;
}