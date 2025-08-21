//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_THREADS 5

typedef struct {
    char operation[MAX_INPUT];
    double num1;
    double num2;
    double result;
    int thread_id;
} thread_data_t;

void *calculate(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    if (strcmp(data->operation, "add") == 0) {
        data->result = data->num1 + data->num2;
    } else if (strcmp(data->operation, "subtract") == 0) {
        data->result = data->num1 - data->num2;
    } else if (strcmp(data->operation, "multiply") == 0) {
        data->result = data->num1 * data->num2;
    } else if (strcmp(data->operation, "divide") == 0) {
        if (data->num2 != 0) {
            data->result = data->num1 / data->num2;
        } else {
            printf("Thread %d: Division by zero error.\n", data->thread_id);
            data->result = NAN;
        }
    } else if (strcmp(data->operation, "sin") == 0) {
        data->result = sin(data->num1);
    } else if (strcmp(data->operation, "cos") == 0) {
        data->result = cos(data->num1);
    } else if (strcmp(data->operation, "tan") == 0) {
        data->result = tan(data->num1);
    } else if (strcmp(data->operation, "log") == 0) {
        if (data->num1 > 0) {
            data->result = log(data->num1);
        } else {
            printf("Thread %d: Logarithm of non-positive number error.\n", data->thread_id);
            data->result = NAN;
        }
    } else {
        printf("Thread %d: Unknown operation '%s'.\n", data->thread_id, data->operation);
        data->result = NAN;
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int count = 0;

    while (1) {
        char operation[MAX_INPUT];
        double num1, num2;

        printf("Enter operation (add, subtract, multiply, divide, sin, cos, tan, log) or 'exit' to quit: ");
        scanf("%s", operation);

        if (strcmp(operation, "exit") == 0) {
            break;
        }

        if (strcmp(operation, "sin") == 0 || strcmp(operation, "cos") == 0 || strcmp(operation, "tan") == 0 || strcmp(operation, "log") == 0) {
            printf("Enter one number: ");
            scanf("%lf", &num1);
            num2 = 0; // Not used for unary operations
        } else {
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
        }

        if (count >= MAX_THREADS) {
            printf("Maximum thread limit reached. Please wait for a thread to finish.\n");
            continue;
        }

        strncpy(thread_data[count].operation, operation, MAX_INPUT);
        thread_data[count].num1 = num1;
        thread_data[count].num2 = num2;
        thread_data[count].thread_id = count;

        pthread_create(&threads[count], NULL, calculate, (void *)&thread_data[count]);
        count++;

        // Wait for threads to complete after creating a few
        if (count >= MAX_THREADS) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(threads[i], NULL);
                printf("Result from thread %d: %f\n", i, thread_data[i].result);
            }
            count = 0; // Reset count after completing all threads
        }
    }

    return 0;
}