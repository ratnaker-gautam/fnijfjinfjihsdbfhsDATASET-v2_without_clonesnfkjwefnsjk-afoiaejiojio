//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define NUM_MONSTERS 5

typedef struct {
    int x, y;
    int hp;
    char symbol;
} Entity;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Entity player;
Entity monsters[NUM_MONSTERS];

void initializeDungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void placePlayer() {
    player.x = 1;
    player.y = 1;
    player.hp = 10;
    player.symbol = '@';
    dungeon[player.y][player.x] = player.symbol;
}

void placeMonsters() {
    srand(time(NULL));
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].x = rand() % (DUNGEON_WIDTH - 1) + 1;
        monsters[i].y = rand() % (DUNGEON_HEIGHT - 1) + 1;
        monsters[i].hp = 3;
        monsters[i].symbol = 'M';
        dungeon[monsters[i].y][monsters[i].x] = monsters[i].symbol;
    }
}

void drawDungeon() {
    system("clear"); // Clear the console screen
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
    printf("Player HP: %d\n", player.hp);
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (newX >= 0 && newX < DUNGEON_WIDTH && newY >= 0 && newY < DUNGEON_HEIGHT) {
        if (dungeon[newY][newX] == '.') {
            dungeon[player.y][player.x] = '.';
            player.x = newX;
            player.y = newY;
            dungeon[player.y][player.x] = player.symbol;
        } else if (dungeon[newY][newX] == 'M') {
            // Simple combat mechanic
            for (int i = 0; i < NUM_MONSTERS; i++) {
                if (monsters[i].x == newX && monsters[i].y == newY) {
                    player.hp -= 1; // Player takes damage
                    monsters[i].hp -= 1; // Monster takes damage

                    if (monsters[i].hp <= 0) {
                        dungeon[monsters[i].y][monsters[i].x] = '.';
                    }
                    break;
                }
            }
        }
    }
}

int main() {
    initializeDungeon();
    placePlayer();
    placeMonsters();

    char command;
    while (player.hp > 0) {
        drawDungeon();
        printf("Enter movement (w/a/s/d): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': movePlayer(0, -1); break; // Up
            case 'a': movePlayer(-1, 0); break; // Left
            case 's': movePlayer(0, 1); break;  // Down
            case 'd': movePlayer(1, 0); break;  // Right
            default: printf("Invalid command.\n");
        }
    }

    printf("Game Over! Your HP reached zero.\n");
    return 0;
}