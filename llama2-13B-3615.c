//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    char name[20];
    int score;
} player_t;

typedef struct {
    player_t players[5];
    int game_state;
} game_t;

game_t game;

void init_game(void);
void handle_input(int key);
void update_game_state(void);
void draw_game(void);

int main(void) {
    init_game();

    while (1) {
        update_game_state();
        draw_game();
        handle_input(getchar());
    }

    return 0;
}

void init_game(void) {
    for (int i = 0; i < 5; i++) {
        game.players[i].name[0] = '\0';
        game.players[i].score = 0;
    }

    game.game_state = 0;
}

void handle_input(int key) {
    if (key == 'q') {
        exit(0);
    } else if (key == 'p') {
        printf("Player %c's turn\n", game.game_state % 5 + 1);
        game.game_state++;
    } else if (key == 'P') {
        printf("Your score is %d\n", game.players[game.game_state % 5].score);
    } else if (key == 'c') {
        char name[20];
        printf("Enter your name: ");
        fgets(name, sizeof(name), stdin);
        strcpy(game.players[game.game_state % 5].name, name);
    } else if (key == 'e') {
        game.game_state = 0;
    }
}

void update_game_state(void) {
    if (game.game_state == 5) {
        game.game_state = 0;
    }
}

void draw_game(void) {
    for (int i = 0; i < 5; i++) {
        printf("%c) %s (%d)\n", i + 1, game.players[i].name, game.players[i].score);
    }

    if (game.game_state % 5 == 0) {
        printf("It's %c's turn\n", game.game_state % 5 + 1);
    }
}