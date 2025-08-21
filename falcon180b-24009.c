//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    int id;
    char name[20];
    int health;
    Coordinate position;
} Entity;

void generateMap(int width, int height, Entity player) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            if (i == player.position.y && j == player.position.x) {
                printf("P");
            } else if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move(Entity* entity, int dx, int dy) {
    entity->position.x += dx;
    entity->position.y += dy;
}

int main() {
    srand(time(0));

    int width = 20;
    int height = 10;

    Entity player = {1, "Player", 100, {0, 0}};
    Entity enemy = {2, "Enemy", 50, {0, 0}};

    generateMap(width, height, player);

    while (1) {
        system("clear");
        generateMap(width, height, player);
        printf("Health: %d\n", player.health);

        int key = getchar();

        switch (key) {
            case 'w':
            case 'W':
                move(&player, 0, -1);
                break;
            case's':
            case 'S':
                move(&player, 0, 1);
                break;
            case 'a':
            case 'A':
                move(&player, -1, 0);
                break;
            case 'd':
            case 'D':
                move(&player, 1, 0);
                break;
            default:
                break;
        }

        if (player.position.x == enemy.position.x && player.position.y == enemy.position.y) {
            player.health -= 10;
        }
    }

    return 0;
}