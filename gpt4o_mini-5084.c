//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 100
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    time_t executeAt;
} Task;

Task taskQueue[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t lock;

void addTask(const char *name, time_t executeAt) {
    pthread_mutex_lock(&lock);
    if (taskCount < MAX_TASKS) {
        strncpy(taskQueue[taskCount].name, name, TASK_NAME_LEN);
        taskQueue[taskCount].executeAt = executeAt;
        taskCount++;
        printf("Task '%s' scheduled to run at %s", name, ctime(&executeAt));
    } else {
        printf("Task queue is full. Unable to add task '%s'.\n", name);
    }
    pthread_mutex_unlock(&lock);
}

void displayTasks() {
    pthread_mutex_lock(&lock);
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("Task %d: %s, scheduled at %s", i+1, taskQueue[i].name, ctime(&taskQueue[i].executeAt));
    }
    pthread_mutex_unlock(&lock);
}

void *runTasks(void *arg) {
    while (1) {
        time_t now = time(NULL);
        pthread_mutex_lock(&lock);
        for (int i = 0; i < taskCount; i++) {
            if (taskQueue[i].executeAt <= now) {
                printf("Executing task '%s' at %s", taskQueue[i].name, ctime(&now));
                // Shift remaining tasks
                for (int j = i; j < taskCount - 1; j++) {
                    taskQueue[j] = taskQueue[j + 1];
                }
                taskCount--;
                i--; // Adjust index after removal
            }
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Check every second
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    pthread_t schedulerThread;

    // Create a thread to run tasks
    if (pthread_create(&schedulerThread, NULL, runTasks, NULL) != 0) {
        perror("Failed to create scheduler thread");
        return 1;
    }

    char command[256];
    while (1) {
        printf("\nEnter command (add/show/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "add") == 0) {
            char taskName[TASK_NAME_LEN];
            int delay;

            printf("Enter task name: ");
            fgets(taskName, sizeof(taskName), stdin);
            taskName[strcspn(taskName, "\n")] = 0; // Remove newline character

            printf("Enter delay in seconds: ");
            scanf("%d", &delay);
            while (getchar() != '\n'); // Clear input buffer

            time_t executeAt = time(NULL) + delay;
            addTask(taskName, executeAt);
        } else if (strcmp(command, "show") == 0) {
            displayTasks();
        } else if (strcmp(command, "exit") == 0) {
            pthread_cancel(schedulerThread);
            pthread_join(schedulerThread, NULL);
            break;
        } else {
            printf("Unknown command. Please use add/show/exit.\n");
        }
    }

    pthread_mutex_destroy(&lock);
    return 0;
}