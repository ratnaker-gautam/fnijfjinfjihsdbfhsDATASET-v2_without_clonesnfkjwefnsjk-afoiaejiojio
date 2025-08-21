//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15
#define PLAYER '@'
#define WALL '#'
#define FOOD '*'

int map[HEIGHT][WIDTH];
int playerX, playerY;
int foodX, foodY;
int score;

void printMap() {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if(x == playerX && y == playerY)
                printf("%c", PLAYER);
            else
                printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void generateFood() {
    do {
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
    } while(map[foodY][foodX] != WALL);

    map[foodY][foodX] = FOOD;
}

void movePlayer(int dx, int dy) {
    playerX += dx;
    playerY += dy;

    if(map[playerY][playerX] != WALL) {
        map[playerY][playerX] = PLAYER;
        map[foodY][foodX] = ' ';
        foodX = playerX;
        foodY = playerY;
        map[playerY][playerX] = FOOD;
        score++;
    } else {
        printf("You hit a wall! Try again.\n");
        playerX -= dx;
        playerY -= dy;
    }
}

int main() {
    srand(time(NULL));

    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            map[y][x] = WALL;
        }
    }

    playerX = WIDTH/2;
    playerY = HEIGHT/2;

    generateFood();

    while(1) {
        printMap();

        int dx, dy;

        printf("Enter direction (w/a/s/d): ");
        scanf("%d", &dx);
        scanf("%d", &dy);

        movePlayer(dx, dy);

        if(score > 100) {
            printf("Congratulations! You won the game!\n");
            break;
        }

        generateFood();
    }

    return 0;
}