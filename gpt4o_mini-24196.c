//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define PLAYER 'P'
#define WALL '#'
#define EMPTY ' '
#define TREASURE 'T'

typedef struct {
    int x;
    int y;
} Player;

char dungeon[HEIGHT][WIDTH];

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                dungeon[i][j] = WALL;
            } else {
                dungeon[i][j] = EMPTY;
            }
        }
    }
}

void generateTreasure() {
    int tx, ty;
    do {
        tx = rand() % (WIDTH - 2) + 1;
        ty = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[ty][tx] != EMPTY);
    dungeon[ty][tx] = TREASURE;
}

void placePlayer(Player *player) {
    player->x = WIDTH / 2;
    player->y = HEIGHT / 2;
    dungeon[player->y][player->x] = PLAYER;
}

void renderDungeon() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

void updatePlayerPosition(Player *player, int newX, int newY) {
    if (dungeon[newY][newX] != WALL) {
        dungeon[player->y][player->x] = EMPTY; // Clear old position
        player->x = newX;
        player->y = newY;
        dungeon[player->y][player->x] = PLAYER; // Update new position
    }
}

void handleInput(Player *player) {
    char input;
    printf("Move (WASD): ");
    scanf(" %c", &input);
    int newX = player->x;
    int newY = player->y;

    switch (input) {
        case 'w': newY--; break;
        case 's': newY++; break;
        case 'a': newX--; break;
        case 'd': newX++; break;
    }
    updatePlayerPosition(player, newX, newY);
}

int main() {
    srand(time(NULL));
    Player player;

    initializeDungeon();
    generateTreasure();
    placePlayer(&player);

    while (1) {
        renderDungeon();
        handleInput(&player);
        if (dungeon[player.y][player.x] == TREASURE) {
            printf("You found the treasure! Game over!\n");
            break;
        }
    }

    return 0;
}