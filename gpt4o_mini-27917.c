//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define DUNGEONS 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    char terrain[HEIGHT][WIDTH];
    char symbols[]; 
} Dungeon;

Dungeon dungeons[DUNGEONS];
Player player;

void initializeDungeon(Dungeon *dungeon) {
    const char *terrainTypes = " .#@*"; // '.' - empty space, '#' - wall, '@' - treasure, '*' - enemy
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 5 == 0) dungeon->terrain[i][j] = '#'; // walls
            else if (rand() % 15 == 0) dungeon->terrain[i][j] = '@'; // treasure
            else if (rand() % 20 == 0) dungeon->terrain[i][j] = '*'; // enemy
            else dungeon->terrain[i][j] = '.';
        }
    }
    dungeon->terrain[1][1] = '>'; // player start point
    player.x = 1;
    player.y = 1;
}

void printDungeon(Dungeon dungeon) {
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf(">");
            } else {
                printf("%c", dungeon.terrain[i][j]);
            }
        }
        printf("\n");
    }
}

void movePlayer(char direction) {
    int newX = player.x, newY = player.y;
    if (direction == 'w') newY--;
    else if (direction == 's') newY++;
    else if (direction == 'a') newX--;
    else if (direction == 'd') newX++;
    
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (dungeons[0].terrain[newY][newX] != '#') {
            player.x = newX;
            player.y = newY;
        }
    }
}

void encounterDungeon() {
    for (int i = 0; i < DUNGEONS; i++) {
        initializeDungeon(&dungeons[i]);
        printDungeon(dungeons[i]);
        char action;
        while (1) {
            printf("\nMove (w/a/s/d)? ");
            scanf(" %c", &action);
            if (action == 'q') {
                printf("Exiting dungeon.\n");
                break;
            }
            movePlayer(action);
            printDungeon(dungeons[i]);
        }
    }
}

int main() {
    srand(time(NULL));
    printf("Welcome to the Dungeon Escape Game!\n");
    encounterDungeon();
    printf("Game Over!\n");
    return 0;
}