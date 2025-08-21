//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM_OF_DIGITS 10
#define MAX_NUM_OF_GUESS 10

struct number {
    int digits[MAX_NUM_OF_DIGITS];
    int length;
};

struct guess {
    int digits[MAX_NUM_OF_DIGITS];
    int length;
};

int compare_numbers(struct number *num1, struct number *num2) {
    int i = 0;
    for (i = 0; i < num1->length; i++) {
        if (num1->digits[i] != num2->digits[i]) {
            break;
        }
    }
    return i;
}

int main() {
    struct number secret_number = {
        .digits = {3, 1, 4, 1, 9, 2, 6, 5, 3},
        .length = 8
    };

    struct guess guess = {
        .digits = {0, 0, 0, 0, 0, 0, 0, 0},
        .length = 0
    };

    int guess_count = 0;
    int correct_guesses = 0;

    while (1) {
        printf("Enter a guess (or 'q' to quit): ");
        char guess_char[MAX_NUM_OF_DIGITS];
        fgets(guess_char, MAX_NUM_OF_DIGITS, stdin);
        guess.length = strlen(guess_char);
        for (int i = 0; i < guess.length; i++) {
            guess.digits[i] = guess_char[i] - '0';
        }

        int compare_result = compare_numbers(&secret_number, &guess);
        if (compare_result == 0) {
            correct_guesses++;
            printf("Correct guess! You guessed the number %s\n", secret_number.digits);
        } else {
            printf("Incorrect guess. The number was %s\n", secret_number.digits);
        }

        if (guess_count >= 10) {
            break;
        }

        guess_count++;
    }

    printf("You guessed %d out of %d numbers correctly\n", correct_guesses, guess_count);

    return 0;
}