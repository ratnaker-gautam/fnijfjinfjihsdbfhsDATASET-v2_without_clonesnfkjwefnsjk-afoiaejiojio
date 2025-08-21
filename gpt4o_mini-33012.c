//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define MAX_INPUT_SIZE 100

typedef struct {
    char operation[MAX_INPUT_SIZE];
    double result;
} Calculation;

void* evaluate(void* arg) {
    Calculation* calc = (Calculation*)arg;

    if (strncmp(calc->operation, "add", 3) == 0) {
        double num1, num2;
        sscanf(calc->operation + 4, "%lf %lf", &num1, &num2);
        calc->result = num1 + num2;
    } else if (strncmp(calc->operation, "subtract", 8) == 0) {
        double num1, num2;
        sscanf(calc->operation + 9, "%lf %lf", &num1, &num2);
        calc->result = num1 - num2;
    } else if (strncmp(calc->operation, "multiply", 8) == 0) {
        double num1, num2;
        sscanf(calc->operation + 9, "%lf %lf", &num1, &num2);
        calc->result = num1 * num2;
    } else if (strncmp(calc->operation, "divide", 6) == 0) {
        double num1, num2;
        sscanf(calc->operation + 7, "%lf %lf", &num1, &num2);
        if (num2 != 0) {
            calc->result = num1 / num2;
        } else {
            printf("Error: Division by zero!\n");
            calc->result = NAN;
        }
    } else if (strncmp(calc->operation, "sin", 3) == 0) {
        double angle;
        sscanf(calc->operation + 4, "%lf", &angle);
        calc->result = sin(angle);
    } else if (strncmp(calc->operation, "cos", 3) == 0) {
        double angle;
        sscanf(calc->operation + 4, "%lf", &angle);
        calc->result = cos(angle);
    } else if (strncmp(calc->operation, "sqrt", 4) == 0) {
        double num;
        sscanf(calc->operation + 5, "%lf", &num);
        if (num >= 0) {
            calc->result = sqrt(num);
        } else {
            printf("Error: Square root of negative number!\n");
            calc->result = NAN;
        }
    } else {
        printf("Error: Unknown operation '%s'\n", calc->operation);
        calc->result = NAN;
    }

    return NULL;
}

int main() {
    pthread_t threads[10];
    Calculation calculations[10];
    int count = 0;

    printf("Asynchronous Scientific Calculator\n");
    printf("Enter operations (add, subtract, multiply, divide, sin, cos, sqrt) followed by the numbers. Type 'exit' to quit.\n");

    while (1) {
        printf("> ");
        char input[MAX_INPUT_SIZE];
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        strncpy(calculations[count].operation, input, MAX_INPUT_SIZE);
        pthread_create(&threads[count], NULL, evaluate, (void*)&calculations[count]);
        count++;

        if (count >= 10) {
            // Wait for all threads to finish before accepting more input
            for (int i = 0; i < count; i++) {
                pthread_join(threads[i], NULL);
                if (!isnan(calculations[i].result)) {
                    printf("Result: %lf\n", calculations[i].result);
                }
            }
            count = 0; // Reset count after joining threads
        }
    }

    // Wait for any remaining threads to finish
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
        if (!isnan(calculations[i].result)) {
            printf("Result: %lf\n", calculations[i].result);
        }
    }

    return 0;
}