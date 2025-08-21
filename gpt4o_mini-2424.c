//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <ctype.h>

#define MAX_THREAD 5
#define BUFFER_SIZE 256

typedef struct {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE];
} DateTask;

void* convert_date(void* arg) {
    DateTask* task = (DateTask*)arg;
    struct tm tm = {0};

    // Example natural language parsing: "next Thursday", "January 1, 2023"
    char* token = strtok(task->input, " ");
    if (strstr(task->input, "next") != NULL) {
        // Handling "next" logic
        token = strtok(NULL, " ");
        if (strcasecmp(token, "Thursday") == 0) {
            time_t now = time(NULL);
            tm = *localtime(&now);
            tm.tm_mday += (4 - tm.tm_wday + 7) % 7 + 7;  // Next Thursday
        }
    } else if (sscanf(task->input, "%s %d, %d", task->output, &tm.tm_mday, &tm.tm_year) == 3) {
        // Handling the specific date format
        tm.tm_year -= 1900; // Year in struct tm is years since 1900
        tm.tm_mon = 0; // January as default, should verify month string
        if (strcasecmp(task->output, "January") == 0) tm.tm_mon = 0;
        else if (strcasecmp(task->output, "February") == 0) tm.tm_mon = 1;
        else if (strcasecmp(task->output, "March") == 0) tm.tm_mon = 2;
        else if (strcasecmp(task->output, "April") == 0) tm.tm_mon = 3;
        else if (strcasecmp(task->output, "May") == 0) tm.tm_mon = 4;
        else if (strcasecmp(task->output, "June") == 0) tm.tm_mon = 5;
        else if (strcasecmp(task->output, "July") == 0) tm.tm_mon = 6;
        else if (strcasecmp(task->output, "August") == 0) tm.tm_mon = 7;
        else if (strcasecmp(task->output, "September") == 0) tm.tm_mon = 8;
        else if (strcasecmp(task->output, "October") == 0) tm.tm_mon = 9;
        else if (strcasecmp(task->output, "November") == 0) tm.tm_mon = 10;
        else if (strcasecmp(task->output, "December") == 0) tm.tm_mon = 11;
        
        time_t date_time = mktime(&tm);
        strftime(task->output, BUFFER_SIZE, "%Y-%m-%d", localtime(&date_time));
    } else {
        snprintf(task->output, BUFFER_SIZE, "Invalid input");
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREAD];
    DateTask tasks[MAX_THREAD];
    int task_count = 0;

    printf("Natural Language Date Converter\n");
    printf("Enter date strings (type 'exit' to quit):\n");

    while (task_count < MAX_THREAD) {
        char input[BUFFER_SIZE];
        printf("Input: ");
        fgets(input, BUFFER_SIZE, stdin);
        
        input[strcspn(input, "\n")] = '\0'; // Remove the newline character

        if (strcasecmp(input, "exit") == 0) {
            break;
        }

        strncpy(tasks[task_count].input, input, BUFFER_SIZE);
        
        if (pthread_create(&threads[task_count], NULL, convert_date, (void*)&tasks[task_count]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }

        task_count++;
    }

    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
        printf("Converted date: %s\n", tasks[i].output);
    }

    return 0;
}