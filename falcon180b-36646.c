//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PLAYERS 4
#define BOARD_SIZE 8
#define NUM_BUTTONS 4

typedef struct {
    bool is_on;
    int x, y;
} Button;

typedef struct {
    char name[20];
    int score;
    bool is_active;
} Player;

Button buttons[NUM_BUTTONS];
Player players[MAX_PLAYERS];
char current_player;

void init_game() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BUTTONS; i++) {
        buttons[i].is_on = false;
        buttons[i].x = rand() % BOARD_SIZE;
        buttons[i].y = rand() % BOARD_SIZE;
    }
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].is_active = false;
        strcpy(players[i].name, "Player ");
        sprintf(&players[i].name[7], "%d", i + 1);
        players[i].score = 0;
    }
    current_player = 0;
}

void draw_board() {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        if (buttons[i].is_on) {
            printf("\033[1;31mX\033[0m");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void play_round() {
    int button_index = rand() % NUM_BUTTONS;
    buttons[button_index].is_on = true;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].is_active && i!= current_player) {
            players[i].score++;
        }
    }
    current_player++;
    if (current_player >= MAX_PLAYERS) {
        current_player = 0;
    }
}

int main() {
    init_game();
    while (true) {
        system("clear");
        printf("Round %d\n", current_player);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].is_active) {
                printf("Player %s: %d points\n", players[i].name, players[i].score);
            }
        }
        draw_board();
        play_round();
        usleep(100000);
    }
    return 0;
}