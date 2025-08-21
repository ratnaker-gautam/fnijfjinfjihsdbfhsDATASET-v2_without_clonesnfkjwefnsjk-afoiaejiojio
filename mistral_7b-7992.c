//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

void print_table(int table[ROWS][COLS]);
int random_number();
int check_guess(int table[ROWS][COLS], int guess);

int main() {
    int table[ROWS][COLS];
    int guess, location[2], num_guesses = 0;

    srand(time(NULL));

    printf("Welcome to the Table Game!\n");

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            table[i][j] = random_number();
        }
    }

    print_table(table);

    while (1) {
        printf("\nYour turn to guess a number between 1 and 10. \n");
        guess = random_number();
        location[0] = check_guess(table, guess);
        location[1] = location[0] / COLS;
        location[0] = location[0] % COLS;

        if (location[0] == -1) {
            printf("Sorry, that number is not in the table.\n");
        } else {
            printf("Congratulations! You found the number %d at row %d and column %d.\n", table[location[1]][location[0]], location[1] + 1, location[0] + 1);
        }

        num_guesses++;
        printf("Number of guesses so far: %d\n", num_guesses);

        char play_again;
        printf("Do you want to play again? (Y/N) ");
        scanf("%c", &play_again);

        if (play_again != 'Y') {
            break;
        }

        system("clear");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                table[i][j] = random_number();
            }
        }

        print_table(table);
    }

    printf("Thanks for playing the Table Game!\n");

    return 0;
}

void print_table(int table[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

int random_number() {
    return rand() % 11 + 1;
}

int check_guess(int table[ROWS][COLS], int guess) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (table[i][j] == guess) {
                return i * COLS + j;
            }
        }
    }

    return -1;
}