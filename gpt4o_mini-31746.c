//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_MONSTERS 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'
#define MONSTER 'M'
#define TREASURE '$'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int isAlive;
} Monster;

void initMap(char map[HEIGHT][WIDTH]);
void placePlayer(char map[HEIGHT][WIDTH], Position *playerPos);
void placeMonsters(char map[HEIGHT][WIDTH], Monster monsters[MAX_MONSTERS], int *monsterCount);
void placeTreasure(char map[HEIGHT][WIDTH]);
void printMap(char map[HEIGHT][WIDTH], Position playerPos);
void movePlayer(char map[HEIGHT][WIDTH], Position *playerPos, char direction);
void checkMonsterEncounter(char map[HEIGHT][WIDTH], Position playerPos, Monster monsters[MAX_MONSTERS], int monsterCount);
int isPositionValid(int x, int y);

int main() {
    char map[HEIGHT][WIDTH];
    Position playerPos;
    Monster monsters[MAX_MONSTERS];
    int monsterCount = 0;
    char command;

    srand(time(NULL)); // Seed random number generator
    initMap(map);
    placePlayer(map, &playerPos);
    placeMonsters(map, monsters, &monsterCount);
    placeTreasure(map);

    while (1) {
        printMap(map, playerPos);
        printf("Enter movement (WASD to move, Q to quit): ");
        scanf(" %c", &command);

        if (command == 'Q' || command == 'q') {
            break; // Exit game on Q/q
        }

        movePlayer(map, &playerPos, command);
        checkMonsterEncounter(map, playerPos, monsters, monsterCount);
    }

    printf("Game Over!\n");
    return 0;
}

void initMap(char map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                map[y][x] = WALL;
            } else {
                map[y][x] = EMPTY;
            }
        }
    }
}

void placePlayer(char map[HEIGHT][WIDTH], Position *playerPos) {
    playerPos->x = 1;
    playerPos->y = 1;
    map[playerPos->y][playerPos->x] = PLAYER;
}

void placeMonsters(char map[HEIGHT][WIDTH], Monster monsters[MAX_MONSTERS], int *monsterCount) {
    while (*monsterCount < MAX_MONSTERS) {
        int x = rand() % (WIDTH - 2) + 1; // valid X position
        int y = rand() % (HEIGHT - 2) + 1; // valid Y position

        if (map[y][x] == EMPTY) {
            monsters[*monsterCount].pos.x = x;
            monsters[*monsterCount].pos.y = y;
            monsters[*monsterCount].isAlive = 1;
            map[y][x] = MONSTER;
            (*monsterCount)++;
        }
    }
}

void placeTreasure(char map[HEIGHT][WIDTH]) {
    int x, y;

    do {
        x = rand() % (WIDTH - 2) + 1;
        y = rand() % (HEIGHT - 2) + 1;
    } while (map[y][x] != EMPTY);

    map[y][x] = TREASURE;
}

void printMap(char map[HEIGHT][WIDTH], Position playerPos) {
    system("clear");  // Clear the console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == playerPos.y && x == playerPos.x) {
                printf("%c ", PLAYER);
            } else {
                printf("%c ", map[y][x]);
            }
        }
        printf("\n");
    }
}

void movePlayer(char map[HEIGHT][WIDTH], Position *playerPos, char direction) {
    int newX = playerPos->x;
    int newY = playerPos->y;

    switch (direction) {
        case 'W':
        case 'w':
            newY--;
            break;
        case 'A':
        case 'a':
            newX--;
            break;
        case 'S':
        case 's':
            newY++;
            break;
        case 'D':
        case 'd':
            newX++;
            break;
        default:
            return; // Invalid command, do nothing
    }

    if (isPositionValid(newX, newY) && map[newY][newX] != WALL) {
        map[playerPos->y][playerPos->x] = EMPTY; // Clear old position
        playerPos->x = newX;
        playerPos->y = newY;
        map[playerPos->y][playerPos->x] = PLAYER; // Set new position
    }
}

void checkMonsterEncounter(char map[HEIGHT][WIDTH], Position playerPos, Monster monsters[MAX_MONSTERS], int monsterCount) {
    for (int i = 0; i < monsterCount; i++) {
        if (monsters[i].isAlive && monsters[i].pos.x == playerPos.x && monsters[i].pos.y == playerPos.y) {
            printf("You encountered a monster! You have been defeated!\n");
            exit(0);  // End game on monster encounter
        }
    }
}

int isPositionValid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}