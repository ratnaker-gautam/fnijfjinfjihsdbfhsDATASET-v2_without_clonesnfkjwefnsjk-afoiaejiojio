//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to hold the math problems and solutions
typedef struct {
    int num1, num2, op; // numbers and operator
    int solution; // solution
} math_problem;

// Array to store the math problems
math_problem problems[10];

// Function to generate a random math problem
void generate_problem() {
    int i, j, k;
    // Generate random numbers and operator
    for (i = 0; i < 3; i++) {
        problems[i].num1 = (rand() % 100) + 1;
        problems[i].num2 = (rand() % 100) + 1;
        problems[i].op = (rand() % 4) + 1; // 1 for addition, 2 for subtraction, 3 for multiplication, 4 for division
    }
    // Generate the solution
    for (j = 0; j < 3; j++) {
        switch (problems[j].op) {
            case 1: // addition
                problems[j].solution = problems[j].num1 + problems[j].num2;
                break;
            case 2: // subtraction
                problems[j].solution = problems[j].num1 - problems[j].num2;
                break;
            case 3: // multiplication
                problems[j].solution = problems[j].num1 * problems[j].num2;
                break;
            case 4: // division
                problems[j].solution = problems[j].num1 / problems[j].num2;
                break;
        }
    }
}

// Function to print the math problems and solutions
void print_problems() {
    int i;
    for (i = 0; i < 3; i++) {
        printf("%d %c %d = %d\n", problems[i].num1,
                                    (char)problems[i].op,
                                    problems[i].num2,
                                    problems[i].solution);
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    generate_problem(); // generate a random math problem
    print_problems(); // print the math problem and solution
    return 0;
}