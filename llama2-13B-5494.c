//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: mathematical
// The Arithmetic Adventure Begins!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_INT 2147483647
#define MAGIC_NUMBER 42

// Global Variables
int num1, num2, sum, difference, product, quotient, remainder;
char operation;

// Function Prototypes
int get_num1();
int get_num2();
int get_operation();
void perform_operation();
void display_result();

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Welcome the User
    printf("Welcome to the Arithmetic Adventure! \n");

    // Initialize Variables
    num1 = get_num1();
    num2 = get_num2();
    operation = get_operation();

    // Perform Arithmetic Operation
    perform_operation();

    // Display Result
    display_result();

    return 0;
}

// Function to Get First Number
int get_num1() {
    printf("Enter the first number: ");
    scanf("%d", &num1);
    return num1;
}

// Function to Get Second Number
int get_num2() {
    printf("Enter the second number: ");
    scanf("%d", &num2);
    return num2;
}

// Function to Get Arithmetic Operation
int get_operation() {
    int choice;
    printf("Enter the arithmetic operation (+, -, *, /): ");
    scanf("%d", &choice);
    return choice;
}

// Function to Perform Arithmetic Operation
void perform_operation() {
    switch (operation) {
        case 1: // Addition
            sum = num1 + num2;
            break;
        case 2: // Subtraction
            difference = num1 - num2;
            break;
        case 3: // Multiplication
            product = num1 * num2;
            break;
        case 4: // Division
            quotient = num1 / num2;
            remainder = num1 % num2;
            break;
        default:
            printf("Invalid operation choice! \n");
            return;
    }
}

// Function to Display Result
void display_result() {
    printf("Result: %d \n", sum);
}