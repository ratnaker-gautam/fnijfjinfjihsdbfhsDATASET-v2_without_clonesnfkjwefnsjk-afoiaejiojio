//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

// Global variables
int invader_x = RIGHT_BOUND;
int invader_y = 0;
int invader_speed = 5;
int player_x = LEFT_BOUND;
int player_y = 20;
int game_over = 0;

void draw_invaders() {
    for (int y = invader_y; y < 10; y++) {
        for (int x = invader_x; x <= RIGHT_BOUND; x++) {
            printf("o ");
        }
        printf("\n");
    }
}

void draw_player() {
    printf("X ");
    for (int x = player_x; x <= player_x + 5; x++) {
        printf("o ");
    }
    printf("\n");
}

void move_invaders() {
    invader_x += invader_speed;
    if (invader_x >= RIGHT_BOUND) {
        invader_y++;
        invader_x = LEFT_BOUND;
    }
}

void move_player() {
    int direction = rand() % 2;
    switch (direction) {
        case 0:
            player_x--;
            break;
        case 1:
            player_x++;
            break;
    }
    if (player_x < LEFT_BOUND) {
        player_x = LEFT_BOUND;
    }
    if (player_x > RIGHT_BOUND) {
        player_x = RIGHT_BOUND;
    }
}

void check_collisions() {
    if (invader_y >= player_y) {
        game_over = 1;
    }
    if (invader_x >= player_x && invader_x <= player_x + 5) {
        game_over = 1;
    }
}

int main() {
    while (!game_over) {
        draw_invaders();
        draw_player();
        move_invaders();
        move_player();
        check_collisions();
        system("pause");
    }

    return 0;
}