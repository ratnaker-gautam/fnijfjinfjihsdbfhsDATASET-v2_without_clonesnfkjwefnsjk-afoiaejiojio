//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    time_t next_run;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void *scheduler(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        time_t current_time = time(NULL);

        for (int i = 0; i < task_count; ++i) {
            if (current_time >= task_list[i].next_run) {
                printf("Executing task: %s\n", task_list[i].name);
                task_list[i].next_run = current_time + task_list[i].interval;
            }
        }

        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}

void add_task(const char *name, int interval) {
    pthread_mutex_lock(&lock);
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN);
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval; // Schedule next run
        task_count++;
        printf("Added task: %s with interval %d seconds\n", name, interval);
    } else {
        printf("Cannot add more tasks. Max limit reached!\n");
    }
    pthread_mutex_unlock(&lock);
}

void remove_task(const char *name) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < task_count; ++i) {
        if (strcmp(task_list[i].name, name) == 0) {
            for (int j = i; j < task_count - 1; ++j) {
                task_list[j] = task_list[j + 1];
            }
            task_count--;
            printf("Removed task: %s\n", name);
            break;
        }
    }
    pthread_mutex_unlock(&lock);
}

void list_tasks() {
    pthread_mutex_lock(&lock);
    printf("Scheduled tasks:\n");
    for (int i = 0; i < task_count; ++i) {
        printf("  Task: %s, Interval: %d seconds, Next Run: %s",
               task_list[i].name, task_list[i].interval, ctime(&task_list[i].next_run));
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t scheduler_thread;
    pthread_mutex_init(&lock, NULL);
    
    // Start the scheduler thread
    pthread_create(&scheduler_thread, NULL, scheduler, NULL);

    char command[100];
    while (1) {
        printf("Enter command (add/remove/list/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "add ", 4) == 0) {
            char name[TASK_NAME_LEN];
            int interval;

            if (sscanf(command + 4, "%s %d", name, &interval) == 2) {
                add_task(name, interval);
            } else {
                printf("Usage: add <task_name> <interval>\n");
            }
        } else if (strncmp(command, "remove ", 7) == 0) {
            remove_task(command + 7);
        } else if (strcmp(command, "list") == 0) {
            list_tasks();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    pthread_cancel(scheduler_thread);
    pthread_join(scheduler_thread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}