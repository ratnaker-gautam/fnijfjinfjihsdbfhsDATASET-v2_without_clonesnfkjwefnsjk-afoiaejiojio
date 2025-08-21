//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define TABLE_SIZE 10
#define PLAYER_COUNT 4

typedef struct player {
    char name[50];
    int score;
} player;

typedef struct table {
    player players[TABLE_SIZE];
    int current_player;
} table;

void init_table(table *t) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        strcpy(t->players[i].name, "Player ");
        t->players[i].score = 0;
    }
    t->current_player = 0;
}

void roll_die(table *t) {
    int roll = (rand() % 6) + 1;
    t->players[t->current_player].score += roll;
    t->current_player = (t->current_player + 1) % TABLE_SIZE;
}

void print_score(table *t) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        printf("%d. %s score: %d\n", i + 1, t->players[i].name, t->players[i].score);
    }
}

void play_game(table *t) {
    int turn = 0;
    while (turn < PLAYER_COUNT) {
        roll_die(t);
        print_score(t);
        turn++;
    }
}

int main() {
    table t;
    init_table(&t);
    play_game(&t);
    return 0;
}