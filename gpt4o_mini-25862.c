//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ENEMIES 3
#define EMPTY ' '
#define PLAYER '@'
#define ENEMY 'E'
#define WALL '#'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Enemy enemies[NUM_ENEMIES];

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = WALL; // Create walls around the map
            } else {
                map[i][j] = EMPTY; // Fill the map with empty spaces
            }
        }
    }
}

void generate_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        int x, y;
        do {
            x = rand() % (MAP_WIDTH - 2) + 1;
            y = rand() % (MAP_HEIGHT - 2) + 1;
        } while (map[y][x] != EMPTY);
        map[y][x] = ENEMY;
        enemies[i].x = x;
        enemies[i].y = y;
    }
}

void place_player() {
    player.x = 1;
    player.y = 1;
    map[player.y][player.x] = PLAYER;
}

void display_map() {
    system("clear || cls");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;

    if (map[new_y][new_x] != WALL) {
        map[player.y][player.x] = EMPTY; // Clear current position
        player.x = new_x;
        player.y = new_y;
        map[player.y][player.x] = PLAYER; // Update new position
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    place_player();
    generate_enemies();

    char input;
    while (1) {
        display_map();
        printf("Move with WASD (W = up, A = left, S = down, D = right, Q = quit): ");
        scanf(" %c", &input);

        if (input == 'q') {
            break;
        } else if (input == 'w') {
            move_player(0, -1);
        } else if (input == 'a') {
            move_player(-1, 0);
        } else if (input == 's') {
            move_player(0, 1);
        } else if (input == 'd') {
            move_player(1, 0);
        } else {
            printf("Invalid input!\n");
        }
        
        // Check for encounters
        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (player.x == enemies[i].x && player.y == enemies[i].y) {
                printf("Encountered an enemy! Flee or fight!\n");
                // You can add additional combat mechanics here
            }
        }
    }

    printf("Game Over!\n");
    return 0;
}