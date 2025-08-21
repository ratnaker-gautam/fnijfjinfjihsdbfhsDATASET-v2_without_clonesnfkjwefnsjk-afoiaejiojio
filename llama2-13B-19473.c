//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <semaphore.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 5
#define MAX_TIME 3600 // 1 hour

typedef struct {
    int pid;
    int prio;
    char *name;
    struct timespec start, due;
} task_t;

typedef struct {
    sem_t sem;
    task_t tasks[MAX_TASKS];
    int running;
    int next;
} scheduler_t;

void init_scheduler(scheduler_t *scheduler) {
    sem_init(&scheduler->sem, 0, MAX_TASKS);
    for (int i = 0; i < MAX_TASKS; i++) {
        scheduler->tasks[i].pid = -1;
        scheduler->tasks[i].prio = 0;
        scheduler->tasks[i].name = NULL;
        scheduler->tasks[i].start.tv_sec = 0;
        scheduler->tasks[i].due.tv_sec = 0;
    }
    scheduler->running = 0;
    scheduler->next = 0;
}

void add_task(scheduler_t *scheduler, char *name, int prio, struct timespec *start, struct timespec *due) {
    for (int i = 0; i < MAX_TASKS; i++) {
        if (scheduler->tasks[i].pid == -1) {
            scheduler->tasks[i].pid = fork();
            if (scheduler->tasks[i].pid == 0) {
                // child process
                close(0); // close stdin
                close(1); // close stdout
                close(2); // close stderr
                dup2(scheduler->next, 0); // redirect stdin to next task
                dup2(scheduler->next, 1); // redirect stdout to next task
                dup2(scheduler->next, 2); // redirect stderr to next task
                break;
            } else {
                // parent process
                scheduler->tasks[i].name = name;
                scheduler->tasks[i].prio = prio;
                scheduler->tasks[i].start = *start;
                scheduler->tasks[i].due = *due;
                sem_post(&scheduler->sem);
            }
            break;
        }
    }
}

void run_scheduler(scheduler_t *scheduler) {
    while (1) {
        sem_wait(&scheduler->sem);
        if (scheduler->running >= MAX_TASKS) {
            // no more tasks to run, wait for next cycle
            sleep(1);
        } else {
            int next = scheduler->next;
            // find the next task to run
            for (int i = 0; i < MAX_TASKS; i++) {
                if (scheduler->tasks[i].pid == -1) {
                    continue;
                }
                if (scheduler->tasks[i].due.tv_sec < time(NULL)) {
                    // this task is due, run it
                    kill(scheduler->tasks[i].pid, SIGCONT);
                    scheduler->running++;
                    break;
                }
            }
            scheduler->next = next;
        }
        sem_post(&scheduler->sem);
    }
}

int main() {
    scheduler_t scheduler;
    init_scheduler(&scheduler);

    char *tasks[] = {"task1", "task2", "task3", "task4"};
    struct timespec starts[] = {{1, 0, 0, 0}, {2, 0, 0, 0}, {3, 0, 0, 0}, {4, 0, 0, 0}};
    struct timespec dues[] = {{2, 0, 0, 0}, {3, 0, 0, 0}, {4, 0, 0, 0}, {5, 0, 0, 0}};

    for (int i = 0; i < sizeof(tasks) / sizeof(char *); i++) {
        add_task(&scheduler, tasks[i], 1, &starts[i], &dues[i]);
    }

    run_scheduler(&scheduler);

    return 0;
}