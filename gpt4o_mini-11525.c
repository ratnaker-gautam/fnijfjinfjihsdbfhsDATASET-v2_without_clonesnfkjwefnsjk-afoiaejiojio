//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define MAX_INPUT 100

// Structure to hold input and result
typedef struct {
    char input[MAX_INPUT];
    double result;
    int valid;
} Calculator;

// Function for handling calculations
void* calculate(void* arg) {
    Calculator* calc = (Calculator*)arg;
    char operator;
    double num1, num2;

    // Extract components from the input string
    if (sscanf(calc->input, "%lf %c %lf", &num1, &operator, &num2) == 3) {
        switch (operator) {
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
                    printf("Error: Division by zero!\n");
                    calc->valid = 0;
                    return NULL;
                }
                break;
            case '^':
                calc->result = pow(num1, num2);
                break;
            case 'r':
                if (num1 < 0) {
                    printf("Error: Cannot compute the square root of a negative number.\n");
                    calc->valid = 0;
                    return NULL;
                } else {
                    calc->result = sqrt(num1);
                }
                break;
            default:
                printf("Error: Invalid operator '%c'\n", operator);
                calc->valid = 0;
                return NULL;
        }
    } else {
        printf("Error: Invalid input format.\n");
        calc->valid = 0;
        return NULL;
    }
    calc->valid = 1;
    return NULL;
}

// Function to get input from the user and calculate results
void* input_thread(void* arg) {
    Calculator* calc = (Calculator*)arg;
    while (1) {
        printf("Enter calculation (e.g., 5 + 3, or 'exit' to quit): ");
        fgets(calc->input, MAX_INPUT, stdin);

        // Check for exit command
        if (strncmp(calc->input, "exit", 4) == 0) {
            printf("Exiting the calculator.\n");
            exit(0);
        }

        pthread_t tid;
        calc->valid = 1; // Reset validity for new calculation
        
        // Create a thread for calculation
        pthread_create(&tid, NULL, calculate, (void*)calc);
        pthread_join(tid, NULL); // Wait for the calculation to finish

        // Print the result if valid
        if (calc->valid) {
            printf("Result: %.2lf\n", calc->result);
        }
    }
    return NULL;
}

int main() {
    Calculator calc;
    pthread_t inputTid;

    // Create a thread for input handling
    pthread_create(&inputTid, NULL, input_thread, (void*)&calc);
    
    // Wait for the input thread to finish (it won't, as it loops indefinitely)
    pthread_join(inputTid, NULL);

    return 0;
}