//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: calm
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

void init_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].health = 100;
    }
}

void update_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].health <= 0) {
            printf("Player %d is dead.\n", i + 1);
            return;
        }

        players[i].health -= 2;

        if (players[i].health < 0) {
            players[i].health = 0;
        }
    }
}

void draw_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%s: %d/%d\n", players[i].name, players[i].health, 100);
    }
}

void handle_input(void) {
    int i;
    char command[20];

    for (i = 0; i < 5; i++) {
        printf("Player %d> ", i + 1);
        fgets(command, 20, stdin);

        if (strcmp(command, "heal") == 0) {
            players[i].health += 20;
            printf("Player %d healed to %d/%d\n", i + 1, players[i].health, 100);
        } else if (strcmp(command, "attack") == 0) {
            players[i].health -= 20;
            printf("Player %d attacked and lost %d health\n", i + 1, players[i].health);
        } else {
            printf("Invalid command. Try 'heal' or 'attack'.\n");
        }
    }
}

int main(void) {
    srand(time(NULL));

    init_players();

    while (1) {
        update_players();
        draw_players();
        handle_input();
    }

    return 0;
}