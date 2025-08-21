//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_DUNGEON_SIZE 20
#define NUM_MONSTERS 5
#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'
#define TREASURE '$'
#define MONSTER 'M'

typedef struct {
    int x, y;
} Position;

typedef struct {
    char dungeon[MAX_DUNGEON_SIZE][MAX_DUNGEON_SIZE];
    Position player;
    Position treasure;
    Position monsters[NUM_MONSTERS];
} GameState;

// Function prototypes
void initializeDungeon(GameState *game);
void generateDungeon(GameState *game);
void placePlayer(GameState *game);
void placeTreasure(GameState *game);
void placeMonsters(GameState *game);
void drawDungeon(GameState *game);
void movePlayer(GameState *game, char direction);
int checkCollision(GameState *game, Position newPos);
void gameLoop(GameState *game);
int isGameOver(GameState *game);

int main() {
    srand(time(NULL));
    GameState game;
    initializeDungeon(&game);
    generateDungeon(&game);
    placePlayer(&game);
    placeTreasure(&game);
    placeMonsters(&game);
    gameLoop(&game);
    return 0;
}

void initializeDungeon(GameState *game) {
    memset(game->dungeon, EMPTY, sizeof(game->dungeon));
    game->player.x = game->player.y = 0;
    game->treasure.x = game->treasure.y = 0;
    for (int i = 0; i < NUM_MONSTERS; i++) {
        game->monsters[i].x = game->monsters[i].y = 0;
    }
}

void generateDungeon(GameState *game) {
    for (int i = 0; i < MAX_DUNGEON_SIZE; i++) {
        for (int j = 0; j < MAX_DUNGEON_SIZE; j++) {
            game->dungeon[i][j] = (rand() % 100) < 20 ? WALL : EMPTY; // 20% walls
        }
    }
}

void placePlayer(GameState *game) {
    do {
        game->player.x = rand() % MAX_DUNGEON_SIZE;
        game->player.y = rand() % MAX_DUNGEON_SIZE;
    } while (game->dungeon[game->player.x][game->player.y] == WALL);
}

void placeTreasure(GameState *game) {
    do {
        game->treasure.x = rand() % MAX_DUNGEON_SIZE;
        game->treasure.y = rand() % MAX_DUNGEON_SIZE;
    } while (game->dungeon[game->treasure.x][game->treasure.y] == WALL || 
             (game->treasure.x == game->player.x && game->treasure.y == game->player.y));
}

void placeMonsters(GameState *game) {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        do {
            game->monsters[i].x = rand() % MAX_DUNGEON_SIZE;
            game->monsters[i].y = rand() % MAX_DUNGEON_SIZE;
        } while (game->dungeon[game->monsters[i].x][game->monsters[i].y] == WALL || 
                 (game->monsters[i].x == game->player.x && game->monsters[i].y == game->player.y));
    }
}

void drawDungeon(GameState *game) {
    system("clear");
    for (int i = 0; i < MAX_DUNGEON_SIZE; i++) {
        for (int j = 0; j < MAX_DUNGEON_SIZE; j++) {
            if (i == game->player.x && j == game->player.y) {
                printf("%c", PLAYER);
            } else if (i == game->treasure.x && j == game->treasure.y) {
                printf("%c", TREASURE);
            } else {
                int monsterFound = 0;
                for (int k = 0; k < NUM_MONSTERS; k++) {
                    if (i == game->monsters[k].x && j == game->monsters[k].y) {
                        printf("%c", MONSTER);
                        monsterFound = 1;
                        break;
                    }
                }
                if (!monsterFound) {
                    printf("%c", game->dungeon[i][j]);
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(GameState *game, char direction) {
    Position newPos = game->player;
    switch (direction) {
        case 'w': newPos.x--; break; // Move up
        case 's': newPos.x++; break; // Move down
        case 'a': newPos.y--; break; // Move left
        case 'd': newPos.y++; break; // Move right
    }
    if (checkCollision(game, newPos) == 0) {
        game->player = newPos;
    }
}

int checkCollision(GameState *game, Position newPos) {
    if (newPos.x < 0 || newPos.x >= MAX_DUNGEON_SIZE || newPos.y < 0 || newPos.y >= MAX_DUNGEON_SIZE) {
        return 1; // Out of bounds
    }
    if (game->dungeon[newPos.x][newPos.y] == WALL) {
        return 1; // Hit a wall
    }
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (newPos.x == game->monsters[i].x && newPos.y == game->monsters[i].y) {
            return 2; // Hit a monster
        }
    }
    return 0; // No collision
}

void gameLoop(GameState *game) {
    char input;
    while (!isGameOver(game)) {
        drawDungeon(game);
        printf("Move (w/a/s/d) or q to quit: ");
        scanf(" %c", &input);
        if (input == 'q') {
            printf("You quit the game!\n");
            break;
        }
        movePlayer(game, input);
    }
    if (isGameOver(game) == 1) {
        printf("You found the treasure! You win!\n");
    } else if (isGameOver(game) == 2) {
        printf("You were caught by a monster! Game over!\n");
    }
}

int isGameOver(GameState *game) {
    if (game->player.x == game->treasure.x && game->player.y == game->treasure.y) {
        return 1; // Player wins
    }
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (game->player.x == game->monsters[i].x && game->player.y == game->monsters[i].y) {
            return 2; // Player loses
        }
    }
    return 0; // Continue playing
}