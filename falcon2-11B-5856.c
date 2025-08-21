//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    ROCK,
    PAPER,
    SCISSORS
} game_option_t;

typedef struct {
    game_option_t option;
    int score;
} player_t;

int compare_options(const void* a, const void* b) {
    player_t* player1 = (player_t*) a;
    player_t* player2 = (player_t*) b;

    if (player1->option == ROCK && player2->option == PAPER) {
        return -1;
    } else if (player1->option == PAPER && player2->option == SCISSORS) {
        return -1;
    } else if (player1->option == SCISSORS && player2->option == ROCK) {
        return -1;
    } else if (player1->option == player2->option) {
        return 0;
    } else {
        return 1;
    }
}

void print_game_result(const player_t* player1, const player_t* player2) {
    if (player1->score == player2->score) {
        printf("It's a tie!\n");
    } else if (player1->score > player2->score) {
        printf("%s wins!\n", player1->option == ROCK? "Rock" : player1->option == PAPER? "Paper" : "Scissors");
    } else {
        printf("%s wins!\n", player2->option == ROCK? "Rock" : player2->option == PAPER? "Paper" : "Scissors");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    player_t player1 = {
       .option = ROCK,
       .score = 0
    };

    player_t player2 = {
       .option = ROCK,
       .score = 0
    };

    while (player1.score < 3 && player2.score < 3) {
        player1.option = rand() % 3;
        player2.option = rand() % 3;

        qsort(&player1, 1, sizeof(player_t), compare_options);
        qsort(&player2, 1, sizeof(player_t), compare_options);

        printf("Player 1: %s\n", player1.option == ROCK? "Rock" : player1.option == PAPER? "Paper" : "Scissors");
        printf("Player 2: %s\n", player2.option == ROCK? "Rock" : player2.option == PAPER? "Paper" : "Scissors");
        print_game_result(&player1, &player2);

        if (player1.score == 0) {
            player1.score = 1;
        } else {
            player1.score = 0;
        }

        if (player2.score == 0) {
            player2.score = 1;
        } else {
            player2.score = 0;
        }
    }

    printf("Game over!\n");
    return 0;
}