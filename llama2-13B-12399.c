//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char name[20];
    int health;
    int score;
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
        players[i].name[0] = '\0';
        players[i].health = 100;
        players[i].score = 0;
    }
}

void update_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].health <= 0) {
            players[i].name[0] = 'X';
            players[i].health = -1;
        }

        if (players[i].score > 100) {
            players[i].score = 0;
        }
    }
}

void draw_players(void) {
    int i;
    char buffer[WIDTH + 1];

    for (i = 0; i < 5; i++) {
        sprintf(buffer, "%s: %d/%d", players[i].name, players[i].health, players[i].score);
        printf("%s\n", buffer);
    }
}

void handle_input(void) {
    int i;
    char command[WIDTH + 1];

    for (i = 0; i < 5; i++) {
        if (getchar() == 'w') {
            players[i].health++;
        } else if (getchar() == 's') {
            players[i].score++;
        } else if (getchar() == 'd') {
            players[i].health--;
        } else if (getchar() == 'q') {
            exit(0);
        }
    }
}