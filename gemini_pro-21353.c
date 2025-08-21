//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int aliens[HEIGHT][WIDTH];
int alien_count;
int alien_speed;
int player_x, player_y;
int player_lives;
int score;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void init_aliens() {
    alien_count = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            aliens[i][j] = 0;
        }
    }
    for (int i = 0; i < HEIGHT - 1; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < 20) {
                aliens[i][j] = 1;
                alien_count++;
            }
        }
    }
}

void init_player() {
    player_x = WIDTH / 2;
    player_y = HEIGHT - 1;
    player_lives = 3;
}

void init_game() {
    init_grid();
    init_aliens();
    init_player();
    alien_speed = 1;
    score = 0;
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void move_aliens() {
    for (int i = 0; i < HEIGHT - 1; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (aliens[i][j] == 1) {
                if (j == WIDTH - 1) {
                    alien_speed = -1;
                } else if (j == 0) {
                    alien_speed = 1;
                }
                aliens[i][j] = 0;
                aliens[i][j + alien_speed] = 1;
            }
        }
    }
}

void move_player(int dx) {
    if (player_x + dx >= 0 && player_x + dx < WIDTH) {
        player_x += dx;
    }
}

void fire_bullet() {
    for (int i = player_y - 1; i >= 0; i--) {
        if (grid[i][player_x] == ' ') {
            grid[i][player_x] = '|';
            break;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < HEIGHT - 1; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (aliens[i][j] == 1 && grid[i][j] == '|') {
                aliens[i][j] = 0;
                grid[i][j] = ' ';
                score++;
            }
            if (aliens[i][j] == 1 && grid[i][j] == 'O') {
                aliens[i][j] = 0;
                grid[i][j] = ' ';
                player_lives--;
            }
        }
    }
}

void game_over() {
    printf("Game over!\n");
    printf("Score: %d\n", score);
}

void victory() {
    printf("Victory!\n");
    printf("Score: %d\n", score);
}

int main() {
    srand(time(NULL));
    init_game();
    draw_grid();

    while (1) {
        int c = getchar();
        switch (c) {
            case 'a':
                move_player(-1);
                break;
            case 'd':
                move_player(1);
                break;
            case ' ':
                fire_bullet();
                break;
            case 'q':
                return 0;
        }

        move_aliens();
        check_collisions();
        draw_grid();

        if (alien_count == 0) {
            victory();
            return 0;
        }
        if (player_lives == 0) {
            game_over();
            return 0;
        }
    }

    return 0;
}