//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    char terrain[MAP_HEIGHT][MAP_WIDTH];
    int treasures;
} Map;

void initializeMap(Map *map) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (rand() % 10 < 2) {
                map->terrain[i][j] = 'T'; // Treasure
                map->treasures++;
            } else {
                map->terrain[i][j] = '.'; // Empty space
            }
        }
    }
}

void printMap(Map *map, Player *player) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player->y && j == player->x) {
                printf("@ "); // Player
            } else {
                printf("%c ", map->terrain[i][j]);
            }
        }
        printf("\n");
    }
    printf("Treasures left: %d\n", map->treasures);
}

int movePlayer(Player *player, const char direction, Map *map) {
    int newX = player->x;
    int newY = player->y;

    switch (direction) {
        case 'w': newY--; break; // Move up
        case 's': newY++; break; // Move down
        case 'a': newX--; break; // Move left
        case 'd': newX++; break; // Move right
    }

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        // Check for treasure
        if (map->terrain[newY][newX] == 'T') {
            map->terrain[newY][newX] = '.'; // Collect treasure
            map->treasures--;
        }
        player->x = newX;
        player->y = newY;
        return 1; // Move successful
    }
    return 0; // Move failed (out of bounds)
}

void gameLoop() {
    Player player = {1, 1};
    Map map;
    map.treasures = 0;
    
    initializeMap(&map);
    printMap(&map, &player);

    while (map.treasures > 0) {
        char input;
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);
        if (movePlayer(&player, input, &map)) {
            printMap(&map, &player);
        } else {
            printf("Can't move that way!\n");
        }
        usleep(100000); // Delay for a better user experience
    }

    printf("Congratulations! You've collected all the treasures!\n");
}

int main() {
    srand(time(NULL));
    gameLoop();
    return 0;
}