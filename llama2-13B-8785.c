//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

typedef struct {
    char name[50];
    int score;
} player_t;

player_t players[ROWS][COLS] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Charlie", 0},
    {"David", 0},
    {"Eve", 0},
    {"Frank", 0},
    {"Grace", 0},
    {"Helen", 0},
    {"Ivy", 0},
    {"Jerry", 0}
};

void init_game() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            players[i][j].score = rand() % 10 + 1;
        }
    }
}

void print_game_state() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", players[i][j].name[j % strlen(players[i][j].name)]);
        }
        printf("\n");
    }
}

void roll_dice() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            players[i][j].score += (rand() % 6) + 1;
        }
    }
}

void end_game() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c %d\n", players[i][j].name, players[i][j].score);
        }
    }
}

int main() {
    init_game();
    print_game_state();
    roll_dice();
    print_game_state();
    end_game();
    return 0;
}