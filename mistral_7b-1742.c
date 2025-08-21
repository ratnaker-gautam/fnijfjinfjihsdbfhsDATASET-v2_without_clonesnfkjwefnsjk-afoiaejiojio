//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_instruction() {
    printf("Welcome to the Grateful Number Guessing Game!\n");
    printf("I will think of a number between 1 and 100. Your task is to guess it.\n");
    printf("For each incorrect guess, I will share some positive affirmations to help you stay motivated.\n");
    printf("Ready to play? Press Enter to start.\n");
    getchar();
    clear_screen();
}

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J");
#endif
}

int generate_random_number() {
    srand(time(NULL));
    return rand() % 101;
}

int main() {
    int number_to_guess = generate_random_number();
    int user_guess;
    int attempts = 0;

    print_instruction();

    while (number_to_guess != user_guess) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &user_guess);

        if (user_guess < number_to_guess) {
            printf("Your guess is too low. Keep going!\n");
            printf("Affirmation: You are capable of achieving great things.\n");
        } else if (user_guess > number_to_guess) {
            printf("Your guess is too high. Keep trying!\n");
            printf("Affirmation: You are making progress, one step at a time.\n");
        }
    }

    clear_screen();
    printf("Congratulations! You guessed the number correctly in %d attempts.\n", attempts + 1);
    printf("Affirmation: You are smart, capable, and deserving of success.\n");
    printf("Thank you for playing the Grateful Number Guessing Game. Press Enter to exit.\n");
    getchar();
    return 0;
}