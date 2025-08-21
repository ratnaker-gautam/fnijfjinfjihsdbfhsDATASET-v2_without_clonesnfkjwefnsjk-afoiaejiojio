//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 10

void print_menu();
int generate_number();
int check_guess(int guess, int number);
void print_winner(int player);

int main() {
    int number, player1_guess, player2_guess, player1_score = 0, player2_score = 0, i;

    srand(time(NULL));
    number = generate_number();

    for (i = 0; i < MAX_TRIES; i++) {
        print_menu();
        scanf("%d%*c", &player1_guess);
        if (check_guess(player1_guess, number) == 1) {
            player1_score++;
            print_winner(1);
            break;
        }

        print_menu();
        scanf("%d%*c", &player2_guess);
        if (check_guess(player2_guess, number) == 1) {
            player2_score++;
            print_winner(2);
            break;
        }
    }

    if (i == MAX_TRIES) {
        printf("The number was %d.\n", number);
        printf("Player 1 scored %d points and Player 2 scored %d points.\n", player1_score, player2_score);
    }

    return 0;
}

void print_menu() {
    printf("\nPlayer 1, enter your guess: ");
}

int generate_number() {
    return rand() % 101;
}

int check_guess(int guess, int number) {
    if (guess > number) {
        printf("Player %d, your guess is too high! Try again.\n", 1);
        return 0;
    } else if (guess < number) {
        printf("Player %d, your guess is too low! Try again.\n", 1);
        return 0;
    } else {
        return 1;
    }
}

void print_winner(int player) {
    if (player == 1) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }
}