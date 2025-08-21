//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 31
#define PACMAN_X 14
#define PACMAN_Y 23

typedef enum {
    PACMAN, GHOST1, GHOST2, GHOST3, GHOST4
} EntityType;

typedef struct {
    EntityType type;
    int x;
    int y;
    int dx;
    int dy;
} Entity;

char map[MAP_HEIGHT][MAP_WIDTH] = {
    "#############################",
    "#.........................#",
    "#.#####################.#",
    "#.#.....................#.#",
    "#.#.###################.#.#",
    "#.#.#..................#.#.#",
    "#.#.#.###########..#####.#.#.#",
    "#.#.#.#.........##..#.....#.#.#.#",
    "#.#.#.#.####..###..##..##.#.#.#.#",
    "#.#.#.#.#...##..###..##..#.#.#.#.#",
    "#.#.#.#.#...#....#....#...#.#.#.#.#",
    "#.#.#.#.#...##.###.##...#.#.#.#.#.#",
    "#.#.#.#.#....#..#...#....#.#.#.#.#.#",
    "#.#.#.#.#..###.#.#.###..#.#.#.#.#.#",
    "#.#.#.#.#...#..#.#..#...#.#.#.#.#.#",
    "#.#.#.#.#...##.###.##...#.#.#.#.#.#",
    "#.#.#.#.#...##..###..##...#.#.#.#.#",
    "#.#.#.#.#....#..#...#....#.#.#.#.#.#",
    "#.#.#.#.#...##.###.##...#.#.#.#.#.#",
    "#.#.#.#.#....#..#...#....#.#.#.#.#.#",
    "#.#.#.#.####..###..##..##.#.#.#.#.#",
    "#.#.#.#.........##..#.....#.#.#.#.#",
    "#.#.###################.#.#",
    "#.#.....................#.#",
    "#.#####################.#",
    "#############################"
};

Entity entities[] = {
    { PACMAN, PACMAN_X, PACMAN_Y, 0, 0 },
    { GHOST1, 12, 14, 0, 0 },
    { GHOST2, 16, 14, 0, 0 },
    { GHOST3, 12, 16, 0, 0 },
    { GHOST4, 16, 16, 0, 0 }
};

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void draw_entities() {
    for (int i = 0; i < sizeof(entities) / sizeof(Entity); i++) {
        Entity entity = entities[i];
        printf("\x1b[%d;%dH", entity.y + 1, entity.x + 1);
        switch (entity.type) {
            case PACMAN:
                printf("O");
                break;
            case GHOST1:
                printf("R");
                break;
            case GHOST2:
                printf("G");
                break;
            case GHOST3:
                printf("B");
                break;
            case GHOST4:
                printf("Y");
                break;
        }
    }
    fflush(stdout);
}

void update_entities() {
    for (int i = 0; i < sizeof(entities) / sizeof(Entity); i++) {
        Entity *entity = &entities[i];

        // Update entity position
        entity->x += entity->dx;
        entity->y += entity->dy;

        // Check for wall collisions
        if (map[entity->y][entity->x] == '#') {
            entity->dx = -entity->dx;
            entity->dy = -entity->dy;
        }

        // Check for entity collisions
        for (int j = 0; j < sizeof(entities) / sizeof(Entity); j++) {
            if (i == j) {
                continue;
            }

            Entity *other = &entities[j];

            if (entity->x == other->x && entity->y == other->y) {
                if (entity->type == PACMAN && other->type == GHOST1) {
                    printf("Game over!\n");
                    exit(0);
                } else if (entity->type == PACMAN && other->type == GHOST2) {
                    printf("Game over!\n");
                    exit(0);
                } else if (entity->type == PACMAN && other->type == GHOST3) {
                    printf("Game over!\n");
                    exit(0);
                } else if (entity->type == PACMAN && other->type == GHOST4) {
                    printf("Game over!\n");
                    exit(0);
                }
            }
        }
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Main game loop
    while (1) {
        // Clear the screen
        printf("\x1b[2J");

        // Draw the map
        draw_map();

        // Draw the entities
        draw_entities();

        // Update the entities
        update_entities();

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}