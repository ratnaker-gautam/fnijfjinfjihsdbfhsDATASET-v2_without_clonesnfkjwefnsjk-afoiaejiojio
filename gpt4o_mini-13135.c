//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10

typedef struct {
    char task_name[50];
    int interval; // in seconds
    int duration; // how long the task runs (in seconds)
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void *task_runner(void *arg) {
    Task *task = (Task *)arg;
    while (1) {
        sleep(task->interval);
        printf("Task '%s' is running...\n", task->task_name);
        sleep(task->duration);
        printf("Task '%s' has finished execution.\n", task->task_name);
    }
    return NULL;
}

void add_task(const char *name, int interval, int duration) {
    if (task_count >= MAX_TASKS) {
        printf("Task list is full! Cannot add more tasks.\n");
        return;
    }
    pthread_mutex_lock(&lock);
    strcpy(task_list[task_count].task_name, name);
    task_list[task_count].interval = interval;
    task_list[task_count].duration = duration;
    task_count++;
    pthread_mutex_unlock(&lock);
}

void list_tasks() {
    pthread_mutex_lock(&lock);
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task Name: %s, Interval: %ds, Duration: %ds\n",
               task_list[i].task_name,
               task_list[i].interval,
               task_list[i].duration);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t threads[MAX_TASKS];
    pthread_mutex_init(&lock, NULL);

    add_task("Task 1", 5, 2); // every 5 seconds, lasts 2 seconds
    add_task("Task 2", 3, 1); // every 3 seconds, lasts 1 second
    add_task("Task 3", 10, 3); // every 10 seconds, lasts 3 seconds

    for (int i = 0; i < task_count; i++) {
        pthread_create(&threads[i], NULL, task_runner, &task_list[i]);
    }

    while (1) {
        char command[50];
        printf("Enter a command (list, add <name> <interval> <duration>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "list", 4) == 0) {
            list_tasks();
        } else if (strncmp(command, "add", 3) == 0) {
            char name[50];
            int interval, duration;
            if (sscanf(command + 4, "%49s %d %d", name, &interval, &duration) == 3) {
                add_task(name, interval, duration);
                pthread_create(&threads[task_count - 1], NULL, task_runner, &task_list[task_count - 1]);
            } else {
                printf("Invalid command format. Use: add <name> <interval> <duration>\n");
            }
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting the scheduler...\n");
            break;
        } else {
            printf("Unknown command! Use: list, add <name> <interval> <duration>, exit\n");
        }
    }

    for (int i = 0; i < task_count; i++) {
        pthread_cancel(threads[i]); // Terminate all threads
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&lock);
    return 0;
}