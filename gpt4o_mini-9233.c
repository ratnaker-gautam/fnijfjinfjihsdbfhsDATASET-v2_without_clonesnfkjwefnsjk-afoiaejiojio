//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAP_WIDTH 40
#define MAP_HEIGHT 20
#define MAX_NUM_ENEMIES 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    char symbol;
    Position pos;
} Entity;

char map[MAP_HEIGHT][MAP_WIDTH];
Entity player;
Entity enemies[MAX_NUM_ENEMIES];

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT-1 || j == 0 || j == MAP_WIDTH-1) {
                map[i][j] = '#'; // walls
            } else {
                map[i][j] = ' '; // empty space
            }
        }
    }
}

void placeEntity(Entity* entity, char symbol) {
    while (1) {
        int x = rand() % (MAP_WIDTH - 2) + 1;
        int y = rand() % (MAP_HEIGHT - 2) + 1;
        if (map[y][x] == ' ') {
            entity->pos.x = x;
            entity->pos.y = y;
            entity->symbol = symbol;
            map[y][x] = symbol;
            break;
        }
    }
}

void initializeGame() {
    srand(time(NULL));
    player.symbol = '@';
    placeEntity(&player, player.symbol);
    for (int i = 0; i < MAX_NUM_ENEMIES; i++) {
        placeEntity(&enemies[i], 'E');
    }
}

void drawMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;

    if (map[new_y][new_x] != '#') {
        map[player.pos.y][player.pos.x] = ' '; // clear old position
        player.pos.x = new_x;
        player.pos.y = new_y;
        map[player.pos.y][player.pos.x] = player.symbol; // update new position
    }
}

void updateEnemies() {
    for (int i = 0; i < MAX_NUM_ENEMIES; i++) {
        int dx = (rand() % 3) - 1; // -1, 0, or 1
        int dy = (rand() % 3) - 1; // -1, 0, or 1
        int new_x = enemies[i].pos.x + dx;
        int new_y = enemies[i].pos.y + dy;
        if (map[new_y][new_x] != '#') {
            map[enemies[i].pos.y][enemies[i].pos.x] = ' '; // clear old position
            enemies[i].pos.x = new_x;
            enemies[i].pos.y = new_y;
            map[enemies[i].pos.y][enemies[i].pos.x] = enemies[i].symbol; // update new position
        }
    }
}

int main() {
    initializeMap();
    initializeGame();
    char input;

    while (1) {
        system("clear"); // clear the console
        drawMap();
        printf("Use WASD to move, Q to quit.\n");

        input = getchar();
        getchar(); // to consume the newline character
        
        if (input == 'q' || input == 'Q') {
            break;
        } else if (input == 'w' || input == 'W') {
            movePlayer(0, -1);
        } else if (input == 's' || input == 'S') {
            movePlayer(0, 1);
        } else if (input == 'a' || input == 'A') {
            movePlayer(-1, 0);
        } else if (input == 'd' || input == 'D') {
            movePlayer(1, 0);
        }

        updateEnemies();
        usleep(200000); // Pause for a brief moment to make game play smoother
    }

    printf("You escaped the realm of surreal madness. Until next time...\n");
    return 0;
}