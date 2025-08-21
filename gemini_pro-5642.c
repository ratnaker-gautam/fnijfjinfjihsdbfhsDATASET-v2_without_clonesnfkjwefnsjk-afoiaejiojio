//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_NUMBERS_PER_PLAYER 5
#define MAX_NUMBERS_TO_BE_DRAWN 75
#define MAX_NUMBERS_DRAWN_BEFORE_BINGO 20

typedef struct {
    int numbers[MAX_NUMBERS_PER_PLAYER];
    int numbers_drawn;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int numbers_drawn[MAX_NUMBERS_TO_BE_DRAWN];
    int numbers_drawn_count;
} Game;

void initialize_game(Game *game) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        game->players[i].numbers_drawn = 0;
        for (int j = 0; j < MAX_NUMBERS_PER_PLAYER; j++) {
            game->players[i].numbers[j] = -1;
        }
    }

    game->numbers_drawn_count = 0;
    for (int i = 0; i < MAX_NUMBERS_TO_BE_DRAWN; i++) {
        game->numbers_drawn[i] = -1;
    }
}

void generate_random_numbers(Player *player) {
    for (int i = 0; i < MAX_NUMBERS_PER_PLAYER; i++) {
        int number = rand() % MAX_NUMBERS_TO_BE_DRAWN + 1;
        while (player->numbers[i] == number) {
            number = rand() % MAX_NUMBERS_TO_BE_DRAWN + 1;
        }
        player->numbers[i] = number;
    }
}

void draw_number(Game *game) {
    int number = rand() % MAX_NUMBERS_TO_BE_DRAWN + 1;
    while (game->numbers_drawn[number] != -1) {
        number = rand() % MAX_NUMBERS_TO_BE_DRAWN + 1;
    }

    game->numbers_drawn[number] = 1;
    game->numbers_drawn_count++;
}

int check_for_bingo(Player *player) {
    int count = 0;
    for (int i = 0; i < MAX_NUMBERS_PER_PLAYER; i++) {
        if (player->numbers[i] != -1) {
            count++;
        }
    }

    return count == MAX_NUMBERS_PER_PLAYER;
}

int main() {
    srand(time(NULL));

    Game game;
    initialize_game(&game);

    for (int i = 0; i < MAX_PLAYERS; i++) {
        generate_random_numbers(&game.players[i]);
    }

    int winner = -1;
    int numbers_drawn = 0;

    while (winner == -1 && numbers_drawn < MAX_NUMBERS_DRAWN_BEFORE_BINGO) {
        draw_number(&game);

        for (int i = 0; i < MAX_PLAYERS; i++) {
            for (int j = 0; j < MAX_NUMBERS_PER_PLAYER; j++) {
                if (game.players[i].numbers[j] == game.numbers_drawn[numbers_drawn]) {
                    game.players[i].numbers_drawn++;
                }
            }

            if (game.players[i].numbers_drawn == MAX_NUMBERS_PER_PLAYER) {
                winner = i;
                break;
            }
        }

        numbers_drawn++;
    }

    if (winner == -1) {
        printf("No winner.\n");
    } else {
        printf("Player %d wins!\n", winner + 1);
    }

    return 0;
}