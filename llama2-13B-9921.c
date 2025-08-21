//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_VALUE -1000
#define MAX_VALUE 1000

// Structure to store a single math problem
typedef struct math_problem {
    int num1, num2, op; // Numbers and operation
    char exp; // Exponent (e^ or nothing)
} math_problem_t;

// Function to read a single math problem from the user
math_problem_t read_math_problem(void) {
    int i, num1, num2;
    char op, exp;

    // Read the numbers and operation
    printf("Enter the first number: ");
    scanf("%d", &num1);
    printf("Enter the second number: ");
    scanf("%d", &num2);
    printf("Enter the operation (+, -, *, /): ");
    scanf(" %c", &op);

    // Read the exponent (e^ or nothing)
    printf("Enter the exponent (e^ or nothing): ");
    scanf(" %c", &exp);

    // Create the math problem structure
    math_problem_t problem;
    problem.num1 = num1;
    problem.num2 = num2;
    problem.op = op;
    problem.exp = exp;

    return problem;
}

// Function to evaluate the math problem
double evaluate(math_problem_t problem) {
    double result;

    // Perform the operation
    switch (problem.op) {
        case '+':
            result = problem.num1 + problem.num2;
            break;
        case '-':
            result = problem.num1 - problem.num2;
            break;
        case '*':
            result = problem.num1 * problem.num2;
            break;
        case '/':
            result = problem.num1 / problem.num2;
            break;
        default:
            result = 0;
            break;
    }

    // Handle exponents (e^)
    if (problem.exp == 'e') {
        result = pow(result, problem.num2);
    }

    return result;
}

// Main function
int main(void) {
    math_problem_t problem;
    double result;

    // Read the first math problem
    problem = read_math_problem();

    // Evaluate the problem
    result = evaluate(problem);

    // Print the result
    printf("The result of %d %c %d is %f\n", problem.num1, problem.op, problem.num2, result);

    // Read the next math problem (optional)
    if (scanf("%d", &problem.num1) == 1 && scanf("%d", &problem.num2) == 1 && scanf(" %c", &problem.op) == 1) {
        // Evaluate the next problem
        result = evaluate(problem);
        printf("The result of %d %c %d is %f\n", problem.num1, problem.op, problem.num2, result);
    }

    return 0;
}