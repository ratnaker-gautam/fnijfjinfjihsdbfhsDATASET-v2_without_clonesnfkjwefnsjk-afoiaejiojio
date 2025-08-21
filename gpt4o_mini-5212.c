//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_MONSTERS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char symbol;
    Position pos;
    int health;
} Monster;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Position player;
Monster monsters[MAX_MONSTERS];

void initializeDungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '.';
        }
    }
}

void placePlayer() {
    player.x = DUNGEON_WIDTH / 2;
    player.y = DUNGEON_HEIGHT / 2;
    dungeon[player.y][player.x] = '@';
}

void placeMonsters() {
    int count = 0;
    while (count < MAX_MONSTERS) {
        int x = rand() % DUNGEON_WIDTH;
        int y = rand() % DUNGEON_HEIGHT;

        if (dungeon[y][x] == '.' && !(x == player.x && y == player.y)) {
            monsters[count].symbol = 'M';
            monsters[count].pos = (Position){x, y};
            monsters[count].health = 3;
            dungeon[y][x] = monsters[count].symbol;
            count++;
        }
    }
}

void printDungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (newX < 0 || newX >= DUNGEON_WIDTH || newY < 0 || newY >= DUNGEON_HEIGHT) {
        return; // Out of bounds
    }

    if (dungeon[newY][newX] == '.') {
        dungeon[player.y][player.x] = '.';
        player.x = newX;
        player.y = newY;
        dungeon[player.y][player.x] = '@';
    } else if (dungeon[newY][newX] == 'M') {
        printf("You encounter a monster!\n");
        for (int i = 0; i < MAX_MONSTERS; i++) {
            if (monsters[i].pos.x == newX && monsters[i].pos.y == newY) {
                monsters[i].health--;
                if (monsters[i].health <= 0) {
                    dungeon[newY][newX] = '.';
                    printf("You defeated the monster!\n");
                } else {
                    printf("The monster has %d health left.\n", monsters[i].health);
                }
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    placePlayer();
    placeMonsters();

    while (1) {
        printDungeon();
        printf("Enter your move (WASD): ");
        char input;
        scanf(" %c", &input);

        switch (input) {
            case 'w': movePlayer(0, -1); break; // Up
            case 's': movePlayer(0, 1); break;  // Down
            case 'a': movePlayer(-1, 0); break; // Left
            case 'd': movePlayer(1, 0); break;  // Right
            default: printf("Invalid input!\n"); break;
        }
    }
    return 0;
}