//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_GHOSTS 2
#define NUM_POINTS 5

typedef struct {
    int x, y;
} Entity;

void initialize_game(Entity *pacman, Entity ghosts[], int *points_collected) {
    pacman->x = 1;
    pacman->y = 1;
    *points_collected = 0;

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].x = rand() % WIDTH;
        ghosts[i].y = rand() % HEIGHT;
    }
}

void display(Entity pacman, Entity ghosts[], int points_collected) {
    system("clear");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                printf("P ");
            } else {
                int ghost_found = 0;
                for (int k = 0; k < NUM_GHOSTS; k++) {
                    if (i == ghosts[k].y && j == ghosts[k].x) {
                        printf("G ");
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    printf(". ");
                }
            }
        }
        printf("\n");
    }
    printf("Points collected: %d\n", points_collected);
}

void move_entity(Entity *entity, int dx, int dy) {
    entity->x += dx;
    entity->y += dy;
    if (entity->x < 0) entity->x = 0;
    if (entity->x >= WIDTH) entity->x = WIDTH - 1;
    if (entity->y < 0) entity->y = 0;
    if (entity->y >= HEIGHT) entity->y = HEIGHT - 1;
}

int check_collision(Entity pacman, Entity ghosts[]) {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            return 1; // Collision occurred
        }
    }
    return 0; // No collision
}

void collect_points(Entity *pacman, int *points_collected) {
    if (pacman->x == 0 && pacman->y == 0) { // Collecting a point at (0,0)
        (*points_collected)++;
    }
}

int main() {
    srand(time(NULL));

    Entity pacman;
    Entity ghosts[NUM_GHOSTS];
    int points_collected;

    initialize_game(&pacman, ghosts, &points_collected);

    char input;
    while (1) {
        display(pacman, ghosts, points_collected);
        
        printf("Enter move (w/a/s/d) or q to quit: ");
        scanf(" %c", &input);
        
        if (input == 'q') {
            break;
        } else if (input == 'w') {
            move_entity(&pacman, 0, -1);
        } else if (input == 's') {
            move_entity(&pacman, 0, 1);
        } else if (input == 'a') {
            move_entity(&pacman, -1, 0);
        } else if (input == 'd') {
            move_entity(&pacman, 1, 0);
        }

        collect_points(&pacman, &points_collected);
        
        if (check_collision(pacman, ghosts)) {
            printf("Game Over! You were caught by a ghost!\n");
            break;
        }

        for (int i = 0; i < NUM_GHOSTS; i++) {
            move_entity(&ghosts[i], (rand() % 3) - 1, (rand() % 3) - 1); // Random movement
        }
    }

    printf("Final score: %d\n", points_collected);
    return 0;
}