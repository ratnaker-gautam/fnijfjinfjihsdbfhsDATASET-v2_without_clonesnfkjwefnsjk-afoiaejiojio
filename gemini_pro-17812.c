//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    char symbol;
} Enemy;

typedef struct {
    Position position;
    int lives;
} Player;

Enemy enemies[100];
Player player;

void initGame() {
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        enemies[i].position.x = rand() % WIDTH;
        enemies[i].position.y = rand() % HEIGHT;
        enemies[i].symbol = 'O';
    }
    player.position.x = WIDTH / 2;
    player.position.y = HEIGHT - 1;
    player.lives = 3;
}

void drawGame() {
    for (int i = 0; i < 100; i++) {
        printf("%c", enemies[i].symbol);
    }
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (player.position.x == j && player.position.y == i) {
                printf("P");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void updateGame() {
    for (int i = 0; i < 100; i++) {
        enemies[i].position.y++;
        if (enemies[i].position.y >= HEIGHT) {
            enemies[i].position.y = 0;
            enemies[i].position.x = rand() % WIDTH;
        }
    }
}

int main() {
    initGame();
    while (player.lives > 0) {
        drawGame();
        updateGame();
        // Get input from the player
        char input;
        scanf(" %c", &input);
        // Move the player
        switch (input) {
            case 'a':
                player.position.x--;
                break;
            case 'd':
                player.position.x++;
                break;
            case 'w':
                player.position.y--;
                break;
            case 's':
                player.position.y++;
                break;
        }
        // Check for collisions
        for (int i = 0; i < 100; i++) {
            if (player.position.x == enemies[i].position.x && player.position.y == enemies[i].position.y) {
                player.lives--;
                enemies[i].position.y = 0;
                enemies[i].position.x = rand() % WIDTH;
            }
        }
    }
    printf("Game over!\n");
    return 0;
}