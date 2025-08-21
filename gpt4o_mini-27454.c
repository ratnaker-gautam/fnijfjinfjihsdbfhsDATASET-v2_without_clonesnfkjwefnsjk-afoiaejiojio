//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_INPUT 100
#define MAX_THREADS 10

typedef struct {
    int decimal_number;
    char hexadecimal[20];
} ConversionTask;

void *convert_to_hex(void *arg) {
    ConversionTask *task = (ConversionTask *)arg;
    int num = task->decimal_number;
    snprintf(task->hexadecimal, sizeof(task->hexadecimal), "%X", num);
    return NULL;
}

void display_menu() {
    printf("Hexadecimal Converter\n");
    printf("=====================\n");
    printf("Enter decimal numbers to convert to hexadecimal.\n");
    printf("Type 'exit' to quit.\n");
}

void prompt_for_input() {
    printf("Enter decimal number: ");
}

int main() {
    pthread_t threads[MAX_THREADS];
    ConversionTask tasks[MAX_THREADS];
    int task_count = 0;
    char input[MAX_INPUT];

    display_menu();

    while (1) {
        prompt_for_input();
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Validate and convert input to integer
        int number = atoi(input);
        if (number >= 0) {
            if (task_count >= MAX_THREADS) {
                printf("Maximum concurrent conversions reached. Please wait...\n");
                continue;  // Skip adding more tasks
            }

            tasks[task_count].decimal_number = number;

            // Create a thread for conversion
            if (pthread_create(&threads[task_count], NULL, convert_to_hex, &tasks[task_count]) != 0) {
                perror("Thread creation failed");
                exit(1);
            }
            task_count++;

            // Wait for a recent task to complete to allow new task entry
            for (int i = 0; i < task_count; i++) {
                pthread_join(threads[i], NULL);
                printf("Decimal: %d -> Hexadecimal: %s\n", tasks[i].decimal_number, tasks[i].hexadecimal);
            }
            task_count = 0;  // Reset task count after processing
        } else {
            printf("Invalid input, please enter a positive integer.\n");
        }
    }

    // Wait for any remaining threads
    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Exiting Hexadecimal Converter. Goodbye!\n");
    return 0;
}