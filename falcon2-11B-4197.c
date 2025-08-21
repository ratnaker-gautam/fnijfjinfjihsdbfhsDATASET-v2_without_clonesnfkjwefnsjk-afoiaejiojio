//Falcon2-11B DATASET v1.0 Category: Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum Options { ROCK, PAPER, SCISSORS };

typedef struct {
    enum Options option;
    int score;
} Game;

int main() {
    srand(time(0));
    Game game = { ROCK, 0 };
    int score = 0;
    printf("Let's play rock-paper-scissors!\n");
    while (1) {
        printf("Enter your choice (rock, paper, scissors): ");
        char choice[10];
        fgets(choice, 10, stdin);
        int option = choice[0] - 'r';
        if (option == game.option) {
            printf("It's a tie!\n");
        } else if (option == ROCK) {
            if (game.option == PAPER) {
                printf("You win!\n");
                score++;
            } else {
                printf("You lose!\n");
            }
            game.option = option;
        } else if (option == PAPER) {
            if (game.option == SCISSORS) {
                printf("You win!\n");
                score++;
            } else {
                printf("You lose!\n");
            }
            game.option = option;
        } else {
            if (game.option == ROCK) {
                printf("You win!\n");
                score++;
            } else {
                printf("You lose!\n");
            }
            game.option = option;
        }
        if (score == 3) {
            printf("You win!\n");
            break;
        }
        printf("Score: %d\n", score);
        printf("Computer's choice: %c\n", game.option + 'r');
        fflush(stdout);
    }
    return 0;
}