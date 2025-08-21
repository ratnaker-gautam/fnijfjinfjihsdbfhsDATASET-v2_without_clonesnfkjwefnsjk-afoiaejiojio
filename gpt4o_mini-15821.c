//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

#define MAX_TASKS 10
#define BUFFER_SIZE 100

typedef struct {
    char name[BUFFER_SIZE];
    int interval; // in seconds
    int repeat;   // number of repetitions, 0 for infinite
    int executed; // how many times task executed
    void (*task_function)(void);
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void print_task() {
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s - every %d seconds - Repeat: %d times\n", 
            i + 1, task_list[i].name, task_list[i].interval, 
            task_list[i].repeat == 0 ? -1 : task_list[i].repeat);
    }
}

void* execute_task(void* arg) {
    Task* t = (Task*)arg;
    while (1) {
        if (t->repeat > 0 && t->executed >= t->repeat) {
            break; // finish if reached execution limit
        }
        sleep(t->interval);
        pthread_mutex_lock(&lock);
        t->executed++;
        pthread_mutex_unlock(&lock);
        if (t->task_function) {
            t->task_function();
        }
    }
    return NULL;
}

void task_hello() {
    printf("Hello World! Task executed at: %ld\n", time(NULL));
}

void task_watch() {
    printf("Watch the clock! Time is: %ld\n", time(NULL));
}

void task_reminder() {
    printf("Don't forget to breathe! Task executed at: %ld\n", time(NULL));
}

void create_task(const char* name, int interval, int repeat, void (*task_func)(void)) {
    if (task_count >= MAX_TASKS) {
        printf("Cannot create more tasks, limit reached.\n");
        return;
    }
    strncpy(task_list[task_count].name, name, BUFFER_SIZE);
    task_list[task_count].interval = interval;
    task_list[task_count].repeat = repeat;
    task_list[task_count].executed = 0;
    task_list[task_count].task_function = task_func;
    task_count++;
}

void list_tasks() {
    printf("\nCurrent Tasks in Scheduler:\n");
    print_task();
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        pthread_mutex_lock(&lock);
        printf("\nShutting down the scheduler gracefully.\n");
        pthread_mutex_unlock(&lock);
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    pthread_mutex_init(&lock, NULL);

    create_task("Greet the World", 5, 0, task_hello);
    create_task("Watch Time", 10, 0, task_watch);
    create_task("Breathing Reminder", 3, 5, task_reminder);

    list_tasks();

    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < task_count; i++) {
        pthread_create(&threads[i], NULL, execute_task, (void*)&task_list[i]);
    }

    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}