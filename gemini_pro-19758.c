//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ALIENS 25

int aliens[MAX_ALIENS][2];
int aliens_count;
int player_x, player_y;
int score;
int lives;
int level;

void init_game() {
    aliens_count = 0;
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i][0] = rand() % (WIDTH - 2) + 1;
        aliens[i][1] = rand() % (HEIGHT - 2) + 1;
    }
    player_x = WIDTH / 2;
    player_y = HEIGHT - 1;
    score = 0;
    lives = 3;
    level = 1;
}

void draw_game() {
    system("clear");
    printf("Level %d Score %d Lives %d\n", level, score, lives);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("@");
            } else if (aliens_count > 0) {
                for (int i = 0; i < aliens_count; i++) {
                    if (x == aliens[i][0] && y == aliens[i][1]) {
                        printf("O");
                    }
                }
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_game() {
    for (int i = 0; i < aliens_count; i++) {
        aliens[i][1]++;
        if (aliens[i][1] >= HEIGHT) {
            aliens[i][0] = rand() % (WIDTH - 2) + 1;
            aliens[i][1] = 1;
        }
    }
}

void move_player(int dx) {
    if (player_x + dx >= 1 && player_x + dx <= WIDTH - 1) {
        player_x += dx;
    }
}

void fire_bullet() {
    int bullet_x = player_x;
    int bullet_y = player_y - 1;
    while (bullet_y >= 0) {
        system("clear");
        draw_game();
        printf("\n");
        for (int i = 0; i < aliens_count; i++) {
            if (bullet_x == aliens[i][0] && bullet_y == aliens[i][1]) {
                aliens[i][0] = rand() % (WIDTH - 2) + 1;
                aliens[i][1] = 1;
                score++;
                break;
            }
        }
        bullet_y--;
        usleep(100000);
    }
}

int main() {
    srand(time(NULL));
    init_game();
    draw_game();
    while (lives > 0 && aliens_count > 0) {
        char input;
        scanf("%c", &input);
        switch (input) {
        case 'a':
        case 'A':
            move_player(-1);
            break;
        case 'd':
        case 'D':
            move_player(1);
            break;
        case ' ':
            fire_bullet();
            break;
        }
        update_game();
        draw_game();
    }
    if (lives == 0) {
        printf("Game Over!\n");
    } else {
        printf("You Win!\n");
    }
    return 0;
}