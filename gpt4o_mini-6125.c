//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_MONSTERS 5
#define EMPTY ' '
#define PLAYER 'P'
#define MONSTER 'M'
#define TREASURE 'T'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Entity;

void initGame(Entity *player, Entity monsters[], Entity *treasure) {
    player->pos.x = 1;
    player->pos.y = 1;
    player->symbol = PLAYER;

    // Place treasure at a random position
    treasure->pos.x = rand() % (WIDTH - 2) + 1;
    treasure->pos.y = rand() % (HEIGHT - 2) + 1;
    treasure->symbol = TREASURE;

    // Place monsters at random positions
    for (int i = 0; i < NUM_MONSTERS; i++) {
        do {
            monsters[i].pos.x = rand() % (WIDTH - 2) + 1;
            monsters[i].pos.y = rand() % (HEIGHT - 2) + 1;
        } while (monsters[i].pos.x == player->pos.x && 
                 monsters[i].pos.y == player->pos.y);
        monsters[i].symbol = MONSTER;
    }
}

void render(Entity *player, Entity monsters[], Entity *treasure) {
    char map[HEIGHT][WIDTH];
    
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            map[y][x] = EMPTY;

    map[player->pos.y][player->pos.x] = player->symbol;
    map[treasure->pos.y][treasure->pos.x] = treasure->symbol;

    for (int i = 0; i < NUM_MONSTERS; i++)
        map[monsters[i].pos.y][monsters[i].pos.x] = monsters[i].symbol;

    // Draw the map
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++)
            printf("%c", map[y][x]);
        printf("\n");
    }
}

void move(Entity *player, char input) {
    switch (input) {
        case 'w': if (player->pos.y > 0) player->pos.y--; break;
        case 's': if (player->pos.y < HEIGHT - 1) player->pos.y++; break;
        case 'a': if (player->pos.x > 0) player->pos.x--; break;
        case 'd': if (player->pos.x < WIDTH - 1) player->pos.x++; break;
    }
}

int checkCollision(Entity *player, Entity monsters[], Entity *treasure) {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (monsters[i].pos.x == player->pos.x && 
            monsters[i].pos.y == player->pos.y) {
            return -1; // Monster collision
        }
    }

    if (treasure->pos.x == player->pos.x && 
        treasure->pos.y == player->pos.y) {
        return 1; // Treasure collected
    }

    return 0; // No collision
}

int main() {
    srand(time(NULL));
    Entity player;
    Entity monsters[NUM_MONSTERS];
    Entity treasure;
    char input;

    initGame(&player, monsters, &treasure);

    do {
        render(&player, monsters, &treasure);
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);
        
        move(&player, input);
        int collisionResult = checkCollision(&player, monsters, &treasure);
        
        if (collisionResult == -1) {
            printf("You got caught by a monster! Game Over.\n");
            break;
        } else if (collisionResult == 1) {
            printf("You found the treasure! You win!\n");
            break;
        }

    } while (1);

    return 0;
}