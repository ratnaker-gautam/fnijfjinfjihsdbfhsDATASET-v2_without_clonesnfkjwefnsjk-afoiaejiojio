//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_INPUT_LENGTH 100
#define MAX_THREADS 10

typedef struct {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH];
} DateTask;

void* convert_date(void* arg) {
    DateTask* task = (DateTask*) arg;

    struct tm tm;
    char buffer[MAX_INPUT_LENGTH];

    // Attempt to parse different formats
    if (strptime(task->input, "%Y-%m-%d", &tm) != NULL) {
        strftime(buffer, sizeof(buffer), "%d-%m-%Y", &tm);
        snprintf(task->output, MAX_INPUT_LENGTH, "Converted Date: %s", buffer);
    } else if (strptime(task->input, "%d/%m/%Y", &tm) != NULL) {
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", &tm);
        snprintf(task->output, MAX_INPUT_LENGTH, "Converted Date: %s", buffer);
    } else if (strptime(task->input, "%B %d, %Y", &tm) != NULL) {
        strftime(buffer, sizeof(buffer), "%d-%m-%Y", &tm);
        snprintf(task->output, MAX_INPUT_LENGTH, "Converted Date: %s", buffer);
    } else {
        snprintf(task->output, MAX_INPUT_LENGTH, "Invalid Date Format: %s", task->input);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    DateTask tasks[MAX_THREADS];
    int count = 0;

    while (count < MAX_THREADS) {
        printf("Enter date in natural language format (or 'exit' to quit): ");
        fgets(tasks[count].input, MAX_INPUT_LENGTH, stdin);
        tasks[count].input[strcspn(tasks[count].input, "\n")] = 0;  // Remove trailing newline

        if (strcmp(tasks[count].input, "exit") == 0) {
            break;
        }

        if (pthread_create(&threads[count], NULL, convert_date, (void*)&tasks[count]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
        count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
        printf("%s\n", tasks[i].output);
    }

    return 0;
}