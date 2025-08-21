//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>

// Function to swap two integers
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to generate random number
int randNumber() {
    int num = 0;
    int max = 100;
    int min = 0;
    while (1) {
        num = (max + min) / 2;
        if (num == 0)
            break;
        else if (num > 99)
            max = num - 1;
        else
            min = num + 1;
    }
    return num;
}

// Function to get user's guess
int getGuess() {
    int guess;
    printf("Enter your guess: ");
    scanf("%d", &guess);
    return guess;
}

// Function to check if guess is correct
int isCorrect(int guess, int num) {
    if (guess == num)
        return 1;
    else if (guess > num)
        return -1;
    else
        return 0;
}

// Function to check if guess is too high
int isTooHigh(int guess, int num) {
    if (guess > num)
        return 1;
    else
        return 0;
}

// Function to check if guess is too low
int isTooLow(int guess, int num) {
    if (guess < num)
        return 1;
    else
        return 0;
}

// Main function
int main() {
    int num;
    int guess;
    int correct = 0;
    int tooHigh = 0;
    int tooLow = 0;

    num = randNumber();
    printf("The number is between 0 and 99\n");
    while (correct!= 1) {
        guess = getGuess();
        if (isCorrect(guess, num)) {
            printf("Congratulations! You guessed the number correctly.\n");
            correct = 1;
        } else if (isTooHigh(guess, num)) {
            printf("Too high!\n");
            tooHigh = 1;
        } else if (isTooLow(guess, num)) {
            printf("Too low!\n");
            tooLow = 1;
        }
    }

    if (tooHigh == 1 || tooLow == 1)
        printf("You didn't guess the number in %d tries!\n", tooHigh + tooLow + correct);

    return 0;
}