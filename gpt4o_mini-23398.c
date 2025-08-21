//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5
#define PLAYER_SYMBOL '@'
#define MONSTER_SYMBOL 'M'
#define EMPTY_SPACE '.'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int health;
} Player;

typedef struct {
    Position pos;
    int health;
} Monster;

char gameMap[MAP_HEIGHT][MAP_WIDTH];
Player player;
Monster monsters[NUM_MONSTERS];

void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            gameMap[y][x] = EMPTY_SPACE;
        }
    }
}

void placePlayer() {
    player.pos.x = MAP_WIDTH / 2;
    player.pos.y = MAP_HEIGHT / 2;
    player.health = 100;
    gameMap[player.pos.y][player.pos.x] = PLAYER_SYMBOL;
}

void placeMonsters() {
    srand(time(NULL));
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].pos.x = rand() % MAP_WIDTH;
        monsters[i].pos.y = rand() % MAP_HEIGHT;
        monsters[i].health = 50;
        while (gameMap[monsters[i].pos.y][monsters[i].pos.x] != EMPTY_SPACE) {
            monsters[i].pos.x = rand() % MAP_WIDTH;
            monsters[i].pos.y = rand() % MAP_HEIGHT;
        }
        gameMap[monsters[i].pos.y][monsters[i].pos.x] = MONSTER_SYMBOL;
    }
}

void printMap() {
    system("clear"); // Use clear command for Linux instead of clrscr
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c ", gameMap[y][x]);
        }
        printf("\n");
    }
    printf("Player Health: %d\n", player.health);
}

void movePlayer(int dx, int dy) {
    int newX = player.pos.x + dx;
    int newY = player.pos.y + dy;
    
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (gameMap[newY][newX] == EMPTY_SPACE) {
            gameMap[player.pos.y][player.pos.x] = EMPTY_SPACE;
            player.pos.x = newX;
            player.pos.y = newY;
            gameMap[player.pos.y][player.pos.x] = PLAYER_SYMBOL;
        } else if (gameMap[newY][newX] == MONSTER_SYMBOL) {
            // Player encounters a monster
            player.health -= 10;
            printf("You encountered a monster! Health decreased!\n");
        }
    }
}

void playerAction() {
    char action;
    printf("Enter move (WASD): ");
    scanf(" %c", &action);
    switch (action) {
        case 'w': case 'W': movePlayer(0, -1); break;
        case 'a': case 'A': movePlayer(-1, 0); break;
        case 's': case 'S': movePlayer(0, 1); break;
        case 'd': case 'D': movePlayer(1, 0); break;
        default: printf("Invalid action!\n");
    }
}

int main() {
    initializeMap();
    placePlayer();
    placeMonsters();
    
    while (player.health > 0) {
        printMap();
        playerAction();
        usleep(500000); // Wait for 0.5 seconds
    }
    
    printf("Game Over! You have died.\n");
    return 0;
}