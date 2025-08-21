//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 1
#define GRAVITY 0.1

typedef struct {
    int x, y;
} Vector;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw(Vector player) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("@");
            } else {
                printf("%c", rand() % 2? "#" : " ");
            }
        }
        printf("\n");
    }
}

void move(Vector *player, int direction) {
    switch (direction) {
        case 0: // Up
            if (player->y > 0 &&!((player->x + 1 >= WIDTH) && (player->x - 1 < 0))) {
                player->y--;
            }
            break;
        case 1: // Down
            if (player->y < HEIGHT - 1 &&!((player->x + 1 >= WIDTH) && (player->x - 1 < 0))) {
                player->y++;
            }
            break;
        case 2: // Left
            if (player->x > 0 &&!((player->y + 1 >= HEIGHT) && (player->y - 1 < 0))) {
                player->x--;
            }
            break;
        case 3: // Right
            if (player->x < WIDTH - 1 &&!((player->y + 1 >= HEIGHT) && (player->y - 1 < 0))) {
                player->x++;
            }
            break;
    }
}

int main() {
    Vector player = {0, 0};
    init();
    while (1) {
        system("clear");
        draw(player);
        int choice;
        printf("Choose a direction (0-3): ");
        scanf("%d", &choice);
        move(&player, choice);
        usleep(100000);
    }
    return 0;
}