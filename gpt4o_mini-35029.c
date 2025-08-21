//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATORS 4

// Function prototypes
void generateRandomNumbers(int *arr, int size);
void performArithmeticOperations(int *arr, int size);
char getOperator(int index);
void printResults(int result, char op, int num);
int calculate(int a, int b, char op);
void displayMenu();
int getChoice();

int main() {
    srand(time(0)); // Seed for random number generation
    int numbers[MAX_NUMBERS];
    int result;

    // Step 1: Generate random numbers
    generateRandomNumbers(numbers, MAX_NUMBERS);

    // Step 2: Display menu and get user choice
    displayMenu();
    int choice = getChoice();

    // Step 3: Perform operations based on user choice
    switch (choice) {
        case 1:
            printf("Performing addition on random numbers:\n");
            result = numbers[0];
            for (int i = 1; i < MAX_NUMBERS; i++) {
                result = calculate(result, numbers[i], getOperator(i));
            }
            printf("Final result of addition: %d\n", result);
            break;
        case 2:
            printf("Performing subtraction on random numbers:\n");
            result = numbers[0];
            for (int i = 1; i < MAX_NUMBERS; i++) {
                result = calculate(result, numbers[i], getOperator(i));
            }
            printf("Final result of subtraction: %d\n", result);
            break;
        case 3:
            printf("Performing multiplication on random numbers:\n");
            result = 1;
            for (int i = 0; i < MAX_NUMBERS; i++) {
                result = calculate(result, numbers[i], '*');
            }
            printf("Final result of multiplication: %d\n", result);
            break;
        case 4:
            printf("Performing division on random numbers:\n");
            result = numbers[0];
            for (int i = 1; i < MAX_NUMBERS; i++) {
                result = calculate(result, numbers[i], getOperator(i));
            }
            printf("Final result of division: %d\n", result);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}

void generateRandomNumbers(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100 + 1; // Random numbers between 1 and 100
    }
}

void performArithmeticOperations(int *arr, int size) {
    // This function is set for further enhancements if needed
}

char getOperator(int index) {
    char operators[MAX_OPERATORS] = {'+', '-', '*', '/'};
    return operators[index % MAX_OPERATORS]; // Cycle through operators
}

void printResults(int result, char op, int num) {
    printf("Result: %d %c %d = %d\n", result, op, num, result);
}

int calculate(int a, int b, char op) {
    switch (op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b != 0) {
                return a / b;
            } else {
                printf("Division by zero is not allowed. Returning last valid result.\n");
                return a;
            }
        default:
            printf("Invalid operator. Returning last valid result.\n");
            return a;
    }
}

void displayMenu() {
    printf("Arithmetic Operations Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("Please choose an operation (1-4): ");
}

int getChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}