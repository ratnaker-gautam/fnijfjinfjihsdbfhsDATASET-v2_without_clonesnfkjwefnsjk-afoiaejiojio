//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: detailed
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
void update_players(void);
void draw_players(void);
void handle_input(void);

int main(void) {
    init_players();

    while (1) {
        update_players();
        draw_players();
        handle_input();
    }

    return 0;
}

void init_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        players[i].name[0] = 'P';
        players[i].health = 100;
    }
}

void update_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].health <= 0) {
            players[i].name[0] = 'E';
        }
        players[i].health -= 2;
    }
}

void draw_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%c %d\n", players[i].name, players[i].health);
    }
}

void handle_input(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (getchar() == 'q') {
            players[i].name[0] = 'E';
        }
    }
}