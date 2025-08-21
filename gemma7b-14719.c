//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define a function to generate random numbers between 1 and 10
int generateRandomNumber() {
    return rand() % 10 + 1;
}

// Define a function to create a question
void createQuestion() {
    int num1 = generateRandomNumber();
    int num2 = generateRandomNumber();
    int operator = generateRandomNumber() % 3;

    switch (operator) {
        case 0:
            printf("What is the sum of %d and %d? ", num1, num2);
            break;
        case 1:
            printf("What is the difference of %d and %d? ", num1, num2);
            break;
        case 2:
            printf("What is the product of %d and %d? ", num1, num2);
            break;
        default:
            printf("What is the quotient of %d and %d? ", num1, num2);
            break;
    }
}

int main() {
    int score = 0;
    int attempts = 3;

    // Create a loop to continue until the user gets a question right or runs out of attempts
    while (attempts > 0) {
        createQuestion();
        int answer = generateRandomNumber();

        // Check if the user's answer is correct
        if (answer == generateRandomNumber()) {
            score++;
            printf("Correct! You have scored %d points. ", score);
        } else {
            attempts--;
            printf("Incorrect. You have %d attempts left.", attempts);
        }
    }

    // Print the final score
    printf("Your final score is %d.", score);

    return 0;
}