//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
int num1, num2, sum, product, square, cube, power;
char operation;

// Function declarations
void get_numbers(void);
void get_operation(void);
void perform_operation(void);
void display_result(void);

int main(void)
{
    // Initialize variables
    num1 = 0;
    num2 = 0;
    sum = 0;
    product = 0;
    square = 0;
    cube = 0;
    power = 0;
    operation = '+';

    // Get numbers from user
    get_numbers();

    // Get operation from user
    get_operation();

    // Perform operation
    perform_operation();

    // Display result
    display_result();

    return 0;
}

// Function to get numbers from user
void get_numbers(void)
{
    printf("Enter the first number: ");
    scanf("%d", &num1);
    printf("Enter the second number: ");
    scanf("%d", &num2);
}

// Function to get operation from user
void get_operation(void)
{
    printf("Enter the operation (+, -, *, /, ^): ");
    scanf(" %c", &operation);
}

// Function to perform operation
void perform_operation(void)
{
    switch (operation) {
        case '+':
            sum = num1 + num2;
            break;
        case '-':
            sum = num1 - num2;
            break;
        case '*':
            product = num1 * num2;
            break;
        case '/':
            if (num2 == 0) {
                printf("Error: division by zero\n");
                return;
            }
            square = num1 / num2;
            break;
        case '^':
            cube = pow(num1, num2);
            break;
        default:
            printf("Invalid operation\n");
            return;
    }
}

// Function to display result
void display_result(void)
{
    printf("Result: %d\n", sum);
    printf("Product: %d\n", product);
    printf("Square: %d\n", square);
    printf("Cube: %d\n", cube);
}