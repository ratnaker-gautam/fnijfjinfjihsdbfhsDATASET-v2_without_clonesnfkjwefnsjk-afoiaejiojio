//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000

// Function to generate random number within the range
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to perform arithmetic operation
int arithmetic_op(int num1, int num2, char op) {
    switch(op) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if(num2 == 0) {
                printf("Error: Division by zero\n");
                exit(1);
            }
            return num1 / num2;
        default:
            printf("Error: Invalid operation\n");
            exit(1);
    }
}

// Function to perform arithmetic operations in post-apocalyptic style
void post_apocalyptic_arithmetic(int num1, int num2, char op) {
    int result;
    char operation[10];
    sprintf(operation, "%c %d %c = ", num1, op, num2);
    result = arithmetic_op(num1, num2, op);
    printf("%s %d\n", operation, result);
}

int main() {
    srand(time(NULL));
    int num1, num2;
    char op;

    // Generate random numbers
    num1 = rand_num(1, MAX_NUM);
    num2 = rand_num(1, MAX_NUM);

    // Perform arithmetic operation
    op = rand() % 4; // 0: +, 1: -, 2: *, 3: /

    // Display result in post-apocalyptic style
    printf("In the wasteland of the post-apocalyptic world, we have to do arithmetic operations with whatever resources we have left.\n");
    printf("Today, we will perform %d %c %d = ", num1, op, num2);
    post_apocalyptic_arithmetic(num1, num2, op);

    return 0;
}