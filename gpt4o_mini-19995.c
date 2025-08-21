//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_DATE_STRING 256
#define MAX_TASKS 10

typedef struct {
    char inputDate[MAX_DATE_STRING];
    char outputDate[MAX_DATE_STRING];
    bool completed;
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* convertDate(void* arg) {
    Task* task = (Task*)arg;

    struct tm tm = {0};
    char* format = "%B %d, %Y"; // User-friendly format
    char* parsedFormat = "%Y-%m-%d"; // Input format

    pthread_mutex_lock(&mutex);
    strptime(task->inputDate, parsedFormat, &tm);
    strftime(task->outputDate, MAX_DATE_STRING, format, &tm);
    task->completed = true;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void addTask(const char* date) {
    if (taskCount < MAX_TASKS) {
        strncpy(tasks[taskCount].inputDate, date, MAX_DATE_STRING);
        tasks[taskCount].completed = false;
        taskCount++;
    } else {
        printf("Maximum task limit reached.\n");
    }
}

void displayResults() {
    printf("\nConversion Results:\n");
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].completed) {
            printf("Input: %s => Output: %s\n", tasks[i].inputDate, tasks[i].outputDate);
        }
    }
}

int main() {
    char input[MAX_DATE_STRING];
    pthread_t threads[MAX_TASKS];

    while (true) {
        printf("Enter a date in YYYY-MM-DD format (or type 'exit' to quit): ");
        fgets(input, MAX_DATE_STRING, stdin);

        // Remove newline
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        addTask(input);

        if (taskCount > 0) {
            pthread_create(&threads[taskCount - 1], NULL, convertDate, (void*)&tasks[taskCount - 1]);
        }

        // Check for completion and join threads
        for (int i = 0; i < taskCount; i++) {
            if (threads[i] && !tasks[i].completed) {
                pthread_join(threads[i], NULL);
                threads[i] = 0; // Reset thread reference
            }
        }

        // Display results so far
        displayResults();
    }

    // Final completion check
    for (int i = 0; i < taskCount; i++) {
        if (threads[i]) {
            pthread_join(threads[i], NULL);
        }
    }
    displayResults();

    return 0;
}