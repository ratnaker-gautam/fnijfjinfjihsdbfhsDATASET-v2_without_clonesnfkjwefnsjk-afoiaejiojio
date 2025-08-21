//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 10
int get_random_number(void) {
    return (rand() % 10) + 1;
}

// Function to calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n-1);
    }
}

// Function to calculate the Fibonacci sequence of a given number
int fibonacci(int n) {
    if (n == 0 || n == 1) {
        return n;
    } else {
        return fibonacci(n-1) + fibonacci(n-2);
    }
}

int main() {
    int num_problems = 5;
    int score = 0;

    // Problem 1: Calculate the factorial of 5
    score += factorial(5);

    // Problem 2: Calculate the Fibonacci sequence of 8
    score += fibonacci(8);

    // Problem 3: Generate a random number between 1 and 10
    int random_number = get_random_number();
    score += random_number;

    // Problem 4: Calculate the factorial of the random number
    score += factorial(random_number);

    // Problem 5: Calculate the Fibonacci sequence of the random number
    score += fibonacci(random_number);

    printf("Your score is: %d\n", score);
    return 0;
}