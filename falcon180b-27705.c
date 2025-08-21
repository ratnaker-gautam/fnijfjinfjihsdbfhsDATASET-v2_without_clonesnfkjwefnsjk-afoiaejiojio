//Falcon-180B DATASET v1.0 Category: Space Invaders Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 30

void draw_board();
void draw_invader();
void draw_player();
void move_invader();
void move_player();
void shoot_player();
void check_collision();

int score = 0;
int game_over = 0;

int player_x = 0;
int player_y = ROW - 2;

int invader_x[10] = {0};
int invader_y[10] = {0};
int invader_speed = 1;
int invader_direction = 1;

int main() {
    srand(time(NULL));

    for(int i = 0; i < 10; i++) {
        invader_x[i] = rand() % (COL - 3) + 2;
        invader_y[i] = rand() % (ROW - 4) + 2;
    }

    while(game_over == 0) {
        system("clear");
        draw_board();
        draw_player();
        draw_invader();
        shoot_player();
        move_player();
        move_invader();
        check_collision();
        printf("Score: %d\n", score);
    }

    return 0;
}

void draw_board() {
    for(int i = 0; i < ROW; i++) {
        for(int j = 0; j < COL; j++) {
            printf("#");
        }
        printf("\n");
    }
}

void draw_player() {
    printf("+");
    printf("-");
    printf("+");
}

void draw_invader() {
    for(int i = 0; i < 10; i++) {
        printf("*");
    }
}

void move_player() {
    if(player_y + 2 < ROW) {
        player_y += 2;
    }
}

void move_invader() {
    for(int i = 0; i < 10; i++) {
        if(invader_y[i] + 2 < ROW) {
            invader_y[i] += 2;
        } else {
            game_over = 1;
        }
    }
}

void shoot_player() {
    printf("-");
}

void check_collision() {
    for(int i = 0; i < 10; i++) {
        if(invader_x[i] == player_x && invader_y[i] == player_y) {
            game_over = 1;
        }
    }
}