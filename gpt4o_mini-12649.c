//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 32

typedef void (*task_func)(void);

typedef struct {
    char name[TASK_NAME_LEN];
    task_func func;
    int interval; // in seconds
    int next_run; // next run time in seconds
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void surprise_task1() {
    printf("🎉 Surprise! Task 1 executed! 🎉\n");
}

void surprise_task2() {
    printf("🎈 Surprise! Task 2 executed! 🎈\n");
}

void surprise_task3() {
    printf("🎊 Surprise! Task 3 executed! 🎊\n");
}

void schedule_task(const char* name, task_func func, int interval) {
    if (task_count < MAX_TASKS) {
        strncpy(tasks[task_count].name, name, TASK_NAME_LEN);
        tasks[task_count].func = func;
        tasks[task_count].interval = interval;
        tasks[task_count].next_run = interval;
        task_count++;
        printf("✔️ Task '%s' scheduled! Interval: %ds\n", name, interval);
    } else {
        fprintf(stderr, "❌ Error: Maximum task limit reached!\n");
    }
}

void execute_tasks() {
    for (int i = 0; i < task_count; ++i) {
        if (tasks[i].next_run <= 0) {
            tasks[i].func();
            tasks[i].next_run = tasks[i].interval; // reset next run
        }
    }
}

void update_tasks() {
    for (int i = 0; i < task_count; ++i) {
        tasks[i].next_run--;
    }
}

void alarm_handler(int signum) {
    update_tasks();
    execute_tasks();
}

void schedule_checker() {
    struct sigaction sa;
    struct itimerval timer;

    sa.sa_handler = alarm_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGALRM, &sa, NULL);

    timer.it_value.tv_sec = 1; // start after 1 second
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1; // repeat every 1 second
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);
}

int main() {
    printf("🗓️ Welcome to the Surprise Task Scheduler! 🗓️\n");

    schedule_task("Confetti Shower", surprise_task1, 3);
    schedule_task("Balloon Drop", surprise_task2, 5);
    schedule_task("Fireworks!", surprise_task3, 7);
    
    schedule_checker();
    
    // Keep the program running to schedule tasks
    while (1) {
        pause(); // wait for signals
    }

    return 0;
}