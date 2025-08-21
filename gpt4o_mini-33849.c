//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5
#define PLAYER_SYMBOL '@'
#define MONSTER_SYMBOL 'M'
#define EMPTY_SPACE ' '

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int health;
} Player;

typedef struct {
    Position position;
    int health;
} Monster;

void initializeMap(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = EMPTY_SPACE;
        }
    }
}

void placePlayer(Player *player, char map[MAP_HEIGHT][MAP_WIDTH]) {
    player->position.x = rand() % MAP_WIDTH;
    player->position.y = rand() % MAP_HEIGHT;
    map[player->position.y][player->position.x] = PLAYER_SYMBOL;
}

void placeMonsters(Monster monsters[NUM_MONSTERS], char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x] != EMPTY_SPACE);

        monsters[i].position.x = x;
        monsters[i].position.y = y;
        monsters[i].health = 1; // Simple health for monsters
        map[y][x] = MONSTER_SYMBOL;
    }
}

void printMap(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void movePlayer(Player *player, char map[MAP_HEIGHT][MAP_WIDTH], char direction) {
    int newX = player->position.x;
    int newY = player->position.y;

    switch (direction) {
        case 'w': newY--; break; // Move up
        case 's': newY++; break; // Move down
        case 'a': newX--; break; // Move left
        case 'd': newX++; break; // Move right
    }

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        map[player->position.y][player->position.x] = EMPTY_SPACE; // Clear old position
        player->position.x = newX;
        player->position.y = newY;
        map[player->position.y][player->position.x] = PLAYER_SYMBOL; // Set new position
    }
}

void monsterTurn(Monster monsters[NUM_MONSTERS], Player *player, char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (monsters[i].health > 0) {
            int monsterX = monsters[i].position.x;
            int monsterY = monsters[i].position.y;

            // Move monster towards player
            if (monsterX < player->position.x) {
                monsters[i].position.x++;
            } else if (monsterX > player->position.x) {
                monsters[i].position.x--;
            }

            if (monsterY < player->position.y) {
                monsters[i].position.y++;
            } else if (monsterY > player->position.y) {
                monsters[i].position.y--;
            }

            // Check for collision with wall
            if (map[monsters[i].position.y][monsters[i].position.x] == EMPTY_SPACE) {
                map[monsterY][monsterX] = EMPTY_SPACE; // Clear old monster position
                map[monsters[i].position.y][monsters[i].position.x] = MONSTER_SYMBOL; // Set new monster position
            }
        }
    }
}

int main() {
    srand(time(NULL));

    char map[MAP_HEIGHT][MAP_WIDTH];
    Player player = { .health = 3 };
    Monster monsters[NUM_MONSTERS];
    
    initializeMap(map);
    placePlayer(&player, map);
    placeMonsters(monsters, map);

    while (player.health > 0) {
        printMap(map);
        printf("Player Health: %d\n", player.health);
        printf("Move (w/a/s/d): ");
        char move = getchar();
        getchar(); // Consume the newline character

        movePlayer(&player, map, move);
        monsterTurn(monsters, &player, map);
        
        // Simplified collision check
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (monsters[i].health > 0 && 
                monsters[i].position.x == player.position.x && 
                monsters[i].position.y == player.position.y) {
                player.health--;
                monsters[i].health = 0; // Monster gets defeated
                printf("You've been attacked by a monster!\n");
            }
        }
    }

    printf("Game Over!\n");
    return 0;
}