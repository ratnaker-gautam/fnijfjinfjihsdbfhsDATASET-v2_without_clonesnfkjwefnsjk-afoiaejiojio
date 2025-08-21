//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_THREADS 5

typedef struct {
    char expression[MAX_INPUT_SIZE];
    double result;
} Calculation;

void* evaluate_expression(void* arg) {
    Calculation* calc = (Calculation*)arg;
    char operation;
    double num1, num2;

    // Simple parser for expressions like "num1 operation num2"
    sscanf(calc->expression, "%lf %c %lf", &num1, &operation, &num2);

    switch (operation) {
        case '+':
            calc->result = num1 + num2;
            break;
        case '-':
            calc->result = num1 - num2;
            break;
        case '*':
            calc->result = num1 * num2;
            break;
        case '/':
            if (num2 != 0) {
                calc->result = num1 / num2;
            } else {
                printf("Error: Division by zero.\n");
                calc->result = NAN;
            }
            break;
        case '^':
            calc->result = pow(num1, num2);
            break;
        case 's':
            calc->result = sin(num1);
            break;
        case 'c':
            calc->result = cos(num1);
            break;
        case 't':
            calc->result = tan(num1);
            break;
        default:
            printf("Error: Unsupported operation '%c'.\n", operation);
            calc->result = NAN;
            break;
    }
  
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    Calculation calculations[MAX_THREADS];
    char input[MAX_INPUT_SIZE];
    int thread_count = 0;

    printf("Welcome to the Multi-threaded Scientific Calculator!\n");
    printf("Enter expressions (num1 operation num2) or 'exit' to quit:\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (thread_count >= MAX_THREADS) {
            printf("Maximum thread limit reached, please wait for current calculations to finish.\n");
            continue;
        }

        strncpy(calculations[thread_count].expression, input, MAX_INPUT_SIZE);
        pthread_create(&threads[thread_count], NULL, evaluate_expression, (void*)&calculations[thread_count]);
        thread_count++;
        
        // Joining threads to prevent resource leaks
        for (int i = 0; i < thread_count; i++) {
            pthread_join(threads[i], NULL);
            printf("Result of '%s' = %.2f\n", calculations[i].expression, calculations[i].result);
            // Resetting for potential reuse
            calculations[i].result = 0;
            calculations[i].expression[0] = '\0'; 
        }
        thread_count = 0; // Reset thread count after joining
    }

    printf("Exiting the calculator. Goodbye!\n");
    return 0;
}