//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char name[20];
    int health;
} player_t;

player_t players[5];

void init_players(void);
void game_loop(void);
void handle_input(char key);

int main(void) {
    init_players();
    game_loop();
    return 0;
}

void init_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        players[i].name[0] = 'P';
        players[i].health = 100;
    }
}

void game_loop(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("Player %c's health: %d\n", players[i].name[0], players[i].health);
        handle_input(getchar());
    }
}

void handle_input(char key) {
    int i;

    for (i = 0; i < 5; i++) {
        if (key == players[i].name[0]) {
            players[i].health--;
            printf("Player %c took damage!\n", players[i].name[0]);
            break;
        }
    }
}