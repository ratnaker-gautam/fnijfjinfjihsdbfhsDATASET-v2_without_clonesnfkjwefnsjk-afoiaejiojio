//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define NUM_MONSTERS 5
#define NUM_TREASURES 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} GameObject;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
GameObject player;
GameObject monsters[NUM_MONSTERS];
GameObject treasures[NUM_TREASURES];

void initializeDungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == 0 || x == DUNGEON_WIDTH - 1 || y == 0 || y == DUNGEON_HEIGHT - 1) {
                dungeon[y][x] = '#'; // Walls
            } else {
                dungeon[y][x] = '.'; // Floor
            }
        }
    }
}

void placeGameObjects() {
    int i;
    // Place player
    player.pos.x = 1;
    player.pos.y = 1;
    dungeon[player.pos.y][player.pos.x] = '@'; // Player symbol

    // Place monsters
    for (i = 0; i < NUM_MONSTERS; i++) {
        do {
            monsters[i].pos.x = rand() % (DUNGEON_WIDTH - 2) + 1;
            monsters[i].pos.y = rand() % (DUNGEON_HEIGHT - 2) + 1;
        } while (dungeon[monsters[i].pos.y][monsters[i].pos.x] != '.');
        monsters[i].symbol = 'M';
        dungeon[monsters[i].pos.y][monsters[i].pos.x] = monsters[i].symbol;
    }

    // Place treasures
    for (i = 0; i < NUM_TREASURES; i++) {
        do {
            treasures[i].pos.x = rand() % (DUNGEON_WIDTH - 2) + 1;
            treasures[i].pos.y = rand() % (DUNGEON_HEIGHT - 2) + 1;
        } while (dungeon[treasures[i].pos.y][treasures[i].pos.x] != '.');
        treasures[i].symbol = 'T';
        dungeon[treasures[i].pos.y][treasures[i].pos.x] = treasures[i].symbol;
    }
}

void drawDungeon() {
    system("clear");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.pos.x + dx;
    int newY = player.pos.y + dy;

    if (dungeon[newY][newX] != '#') {
        if (dungeon[newY][newX] == 'M') {
            printf("You encountered a monster!\n");
            dungeon[newY][newX] = '@'; // Replace with player symbol
            dungeon[player.pos.y][player.pos.x] = '.'; // Clear old position
            player.pos.x = newX;
            player.pos.y = newY;
            drawDungeon();
            // Here, you can add combat system if necessary
        } else if (dungeon[newY][newX] == 'T') {
            printf("You found a treasure!\n");
            dungeon[newY][newX] = '@'; // Replace with player symbol
            dungeon[player.pos.y][player.pos.x] = '.'; // Clear old position
            player.pos.x = newX;
            player.pos.y = newY;
            drawDungeon();
        } else {
            dungeon[newY][newX] = '@'; // Move player
            dungeon[player.pos.y][player.pos.x] = '.'; // Clear old position
            player.pos.x = newX;
            player.pos.y = newY;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random generation
    initializeDungeon();
    placeGameObjects();
    drawDungeon();

    char command;
    while (1) {
        printf("Enter command (WASD to move, Q to quit): ");
        command = getchar(); // Get user input
        getchar(); // Consume newline

        if (command == 'W' || command == 'w') {
            movePlayer(0, -1);
        } else if (command == 'A' || command == 'a') {
            movePlayer(-1, 0);
        } else if (command == 'S' || command == 's') {
            movePlayer(0, 1);
        } else if (command == 'D' || command == 'd') {
            movePlayer(1, 0);
        } else if (command == 'Q' || command == 'q') {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }
    return 0;
}