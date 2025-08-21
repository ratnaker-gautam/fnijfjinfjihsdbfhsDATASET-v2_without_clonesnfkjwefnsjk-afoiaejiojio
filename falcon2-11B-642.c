//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

typedef struct {
    int x, y, dx, dy;
    int lives, score;
} Player;

typedef struct {
    int x, y, dx, dy;
    int score;
} Enemy;

int main() {
    srand(time(NULL));

    Player player;
    Enemy enemy;

    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT / 2;
    player.dx = 0;
    player.dy = 0;
    player.lives = 3;
    player.score = 0;

    enemy.x = rand() % SCREEN_WIDTH;
    enemy.y = rand() % SCREEN_HEIGHT;
    enemy.dx = rand() % 2 == 0? 1 : -1;
    enemy.dy = rand() % 2 == 0? 1 : -1;
    enemy.score = 0;

    while (player.lives > 0) {
        printf("\033[2J"); // Clear the screen
        printf("\033[1;1H"); // Move cursor to top left corner

        for (int i = 0; i < SCREEN_HEIGHT; i++) {
            for (int j = 0; j < SCREEN_WIDTH; j++) {
                if (i == player.y && j == player.x) {
                    printf("O");
                } else if (i == enemy.y && j == enemy.x) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        printf("\033[1;1H"); // Move cursor to top left corner

        if (player.x < enemy.x && player.dx < 0) {
            player.dx = -player.dx;
            player.x += player.dx;
        } else if (player.x > enemy.x && player.dx > 0) {
            player.dx = -player.dx;
            player.x += player.dx;
        } else if (player.y < enemy.y && player.dy < 0) {
            player.dy = -player.dy;
            player.y += player.dy;
        } else if (player.y > enemy.y && player.dy > 0) {
            player.dy = -player.dy;
            player.y += player.dy;
        } else if (player.x == enemy.x && player.y == enemy.y) {
            player.lives--;
            printf("Game over! Score: %d\n", player.score);
        }

        if (player.lives > 0) {
            printf("Score: %d\n", player.score);
        }

        enemy.x += enemy.dx;
        enemy.y += enemy.dy;
        if (enemy.x < 0 || enemy.x >= SCREEN_WIDTH || enemy.y < 0 || enemy.y >= SCREEN_HEIGHT) {
            enemy.x = rand() % SCREEN_WIDTH;
            enemy.y = rand() % SCREEN_HEIGHT;
            enemy.dx = rand() % 2 == 0? 1 : -1;
            enemy.dy = rand() % 2 == 0? 1 : -1;
        }

        player.score += 1;
    }

    return 0;
}