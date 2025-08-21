//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 40
#define MAP_HEIGHT 20
#define MAX_MONSTERS 10
#define PLAYER_SYMBOL '@'
#define MONSTER_SYMBOL 'M'
#define EMPTY_SPACE '.'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
} Player;

typedef struct {
    Position position;
} Monster;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Monster monsters[MAX_MONSTERS];
int monsterCount;

void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = EMPTY_SPACE;
        }
    }
}

void placePlayer() {
    player.position.x = MAP_WIDTH / 2;
    player.position.y = MAP_HEIGHT / 2;
    map[player.position.y][player.position.x] = PLAYER_SYMBOL;
}

void placeMonsters() {
    monsterCount = rand() % (MAX_MONSTERS + 1); // Random number of monsters
    for (int i = 0; i < monsterCount; i++) {
        monsters[i].position.x = rand() % MAP_WIDTH;
        monsters[i].position.y = rand() % MAP_HEIGHT;

        // Ensure the monster does not spawn on the player
        while (map[monsters[i].position.y][monsters[i].position.x] != EMPTY_SPACE) {
            monsters[i].position.x = rand() % MAP_WIDTH;
            monsters[i].position.y = rand() % MAP_HEIGHT;
        }

        map[monsters[i].position.y][monsters[i].position.x] = MONSTER_SYMBOL;
    }
}

void displayMap() {
    system("clear"); // Clear the terminal for better viewing (works on Linux)
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
    printf("Player Position: (%d, %d)\n", player.position.x, player.position.y);
}

void movePlayer(char direction) {
    int newX = player.position.x;
    int newY = player.position.y;

    switch (direction) {
        case 'w': newY--; break; // Move up
        case 's': newY++; break; // Move down
        case 'a': newX--; break; // Move left
        case 'd': newX++; break; // Move right
    }

    // Check for map boundaries
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (map[newY][newX] == EMPTY_SPACE) {
            map[player.position.y][player.position.x] = EMPTY_SPACE; // Clear old position
            player.position.x = newX;
            player.position.y = newY;
            map[player.position.y][player.position.x] = PLAYER_SYMBOL; // Set new position
        }
    }
}

int main() {
    srand(time(NULL));
    initializeMap();
    placePlayer();
    placeMonsters();

    char input;
    while (1) {
        displayMap();
        printf("Enter w/a/s/d to move or q to quit: ");
        input = getchar();
        getchar(); // consume newline

        if (input == 'q') break;

        movePlayer(input);
    }

    printf("Game Over!\n");
    return 0;
}