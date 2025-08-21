//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEVEL 10
#define MAX_SCORE 100

typedef struct {
    int level;
    int score;
} player_t;

player_t player;

void init_player(void) {
    player.level = 1;
    player.score = 1;
}

void roll_dice(void) {
    int dice1, dice2;
    dice1 = roll_random(1, 6);
    dice2 = roll_random(1, 6);
    player.score += dice1 + dice2;
}

int roll_random(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

void level_up(void) {
    player.level++;
    player.score = 0;
}

void game_over(void) {
    printf("Game Over! You scored %d points.\n", player.score);
    exit(0);
}

int main(void) {
    init_player();

    while (1) {
        roll_dice();
        printf("Level %d, Score %d\n", player.level, player.score);

        if (player.score >= MAX_SCORE) {
            game_over();
        }

        if (player.level >= MAX_LEVEL) {
            game_over();
        }

        if (rand() % 2) {
            level_up();
        }
    }

    return 0;
}