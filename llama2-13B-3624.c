//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

typedef struct {
    char name[50];
    int points;
} player_t;

typedef struct {
    char message[100];
} game_t;

game_t game;
player_t players[5];

void init_game() {
    srand(time(NULL));

    strcpy(game.message, "Welcome to C Table Game!");

    for (int i = 0; i < 5; i++) {
        players[i].points = 0;
        players[i].name[0] = '\0';
    }
}

void update_game() {
    for (int i = 0; i < 5; i++) {
        if (players[i].points > 0) {
            sprintf(game.message, "Player %d has %d points!", i + 1, players[i].points);
        } else {
            sprintf(game.message, "All players have 0 points.");
        }
    }
}

void handle_input(char input) {
    if (input == 'q') {
        game.message[0] = '\0';
    } else if (input == 'p') {
        for (int i = 0; i < 5; i++) {
            if (players[i].points > 0) {
                players[i].points--;
                break;
            }
        }
    } else if (input == 'P') {
        for (int i = 0; i < 5; i++) {
            if (players[i].points < 10) {
                players[i].points++;
                break;
            }
        }
    }
}

void draw_game() {
    printf("Game: %s\n", game.message);

    for (int i = 0; i < 5; i++) {
        printf("Player %d: %d points\n", i + 1, players[i].points);
    }
}

int main() {
    init_game();

    while (1) {
        char input = getchar();
        handle_input(input);
        update_game();
        draw_game();
    }

    return 0;
}