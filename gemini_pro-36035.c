//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

#define NUM_TASKS 3

typedef struct {
    int id;
    int interval;
    void (*task)(void *);
    void *arg;
} task_t;

static task_t tasks[NUM_TASKS];

static void task1(void *arg)
{
    printf("Task 1 running\n");
}

static void task2(void *arg)
{
    printf("Task 2 running\n");
}

static void task3(void *arg)
{
    printf("Task 3 running\n");
}

static void timer_handler(int signum)
{
    static int i;

    tasks[i].task(tasks[i].arg);
    i = (i + 1) % NUM_TASKS;
}

int main(void)
{
    struct sigaction sa;
    struct itimerval timer;

    tasks[0].id = 1;
    tasks[0].interval = 1;
    tasks[0].task = task1;
    tasks[0].arg = NULL;

    tasks[1].id = 2;
    tasks[1].interval = 2;
    tasks[1].task = task2;
    tasks[1].arg = NULL;

    tasks[2].id = 3;
    tasks[2].interval = 3;
    tasks[2].task = task3;
    tasks[2].arg = NULL;

    sa.sa_handler = timer_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGALRM, &sa, NULL);

    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, NULL);

    while (1) {
        sleep(1);
    }

    return 0;
}