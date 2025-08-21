//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    time_t scheduled_time;
    int priority;
    int id;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

pthread_mutex_t task_mutex;

void* execute_task(void* task) {
    Task* t = (Task*)task;
    printf("Executing Task ID: %d, Name: %s\n", t->id, t->name);
    sleep(2); // Simulate task execution time
    printf("Task ID: %d Completed\n", t->id);
    return NULL;
}

void schedule_task(char* name, int delay, int priority) {
    pthread_mutex_lock(&task_mutex);

    if (task_count >= MAX_TASKS) {
        printf("Task limit reached, cannot schedule more tasks\n");
        pthread_mutex_unlock(&task_mutex);
        return;
    }

    Task new_task;
    strncpy(new_task.name, name, TASK_NAME_LEN);
    new_task.scheduled_time = time(NULL) + delay;
    new_task.priority = priority;
    new_task.id = task_count;

    task_list[task_count++] = new_task;
    pthread_mutex_unlock(&task_mutex);
}

void sort_tasks() {
    for (int i = 0; i < task_count - 1; i++) {
        for (int j = 0; j < task_count - i - 1; j++) {
            if (task_list[j].scheduled_time > task_list[j + 1].scheduled_time ||
                (task_list[j].scheduled_time == task_list[j + 1].scheduled_time && 
                 task_list[j].priority < task_list[j + 1].priority)) {
                Task temp = task_list[j];
                task_list[j] = task_list[j + 1];
                task_list[j + 1] = temp;
            }
        }
    }
}

void run_scheduler() {
    while (1) {
        sort_tasks();

        time_t now = time(NULL);
        int tasks_executed = 0;

        for (int i = 0; i < task_count; i++) {
            if (task_list[i].scheduled_time <= now) {
                pthread_t thread;
                pthread_create(&thread, NULL, execute_task, &task_list[i]);
                pthread_detach(thread); // Allow the thread to run independently
                tasks_executed++;
            }
        }

        // Remove executed tasks from the list
        for (int i = 0; i < tasks_executed; i++) {
            memmove(task_list, task_list + 1, (task_count - 1) * sizeof(Task));
            task_count--;
        }

        sleep(1); // Wait before checking for tasks again
    }
}

int main() {
    pthread_mutex_init(&task_mutex, NULL);

    schedule_task("Task 1", 5, 1);
    schedule_task("Task 2", 3, 2);
    schedule_task("Task 3", 10, 1);
    schedule_task("Task 4", 7, 2);
    schedule_task("Task 5", 1, 3);

    printf("Scheduler started. Tasks are being processed...\n");
    run_scheduler();

    pthread_mutex_destroy(&task_mutex);
    return 0;
}