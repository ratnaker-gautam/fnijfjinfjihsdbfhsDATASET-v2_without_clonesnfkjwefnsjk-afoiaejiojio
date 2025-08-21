//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ASTEROIDS 5
#define NUM_PLANETS 3

typedef struct {
    int x;
    int y;
} Coordinates;

typedef struct {
    Coordinates position;
    int collected;
} Player;

typedef struct {
    Coordinates position;
    int is_collected;
} Planet;

typedef struct {
    Coordinates position;
} Asteroid;

void initialize_player(Player *player) {
    player->position.x = 1;
    player->position.y = 1;
    player->collected = 0;
}

void initialize_planets(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].position.x = rand() % WIDTH;
        planets[i].position.y = rand() % HEIGHT;
        planets[i].is_collected = 0;
    }
}

void initialize_asteroids(Asteroid asteroids[], int num_asteroids) {
    for (int i = 0; i < num_asteroids; i++) {
        asteroids[i].position.x = rand() % WIDTH;
        asteroids[i].position.y = rand() % HEIGHT;
    }
}

void draw(Player player, Planet planets[], int num_planets, Asteroid asteroids[], int num_asteroids) {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player.position.x == x && player.position.y == y) {
                printf("P ");
            } else {
                int is_empty = 1;

                for (int i = 0; i < num_planets; i++) {
                    if (planets[i].position.x == x && planets[i].position.y == y && !planets[i].is_collected) {
                        printf("O ");
                        is_empty = 0;
                        break;
                    }
                }

                for (int i = 0; i < num_asteroids; i++) {
                    if (asteroids[i].position.x == x && asteroids[i].position.y == y) {
                        printf("X ");
                        is_empty = 0;
                        break;
                    }
                }

                if (is_empty) {
                    printf(". ");
                }
            }
        }
        printf("\n");
    }
    printf("Planets collected: %d\n", player.collected);
}

int check_collision(Player player, Asteroid asteroids[], int num_asteroids) {
    for (int i = 0; i < num_asteroids; i++) {
        if (player.position.x == asteroids[i].position.x && player.position.y == asteroids[i].position.y) {
            return 1; // Collision with asteroid
        }
    }
    return 0; // No collision
}

int check_planet_collection(Player *player, Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        if (player->position.x == planets[i].position.x && player->position.y == planets[i].position.y && !planets[i].is_collected) {
            planets[i].is_collected = 1;
            player->collected++;
            return 1; // Planet collected
        }
    }
    return 0; // No planet collected
}

void move_player(Player *player, char direction) {
    switch (direction) {
        case 'w': if (player->position.y > 0) player->position.y--; break; // Up
        case 's': if (player->position.y < HEIGHT - 1) player->position.y++; break; // Down
        case 'a': if (player->position.x > 0) player->position.x--; break; // Left
        case 'd': if (player->position.x < WIDTH - 1) player->position.x++; break; // Right
    }
}

int main() {
    srand(time(0));

    Player player;
    Planet planets[NUM_PLANETS];
    Asteroid asteroids[NUM_ASTEROIDS];

    initialize_player(&player);
    initialize_planets(planets, NUM_PLANETS);
    initialize_asteroids(asteroids, NUM_ASTEROIDS);

    char command;
    while (1) {
        draw(player, planets, NUM_PLANETS, asteroids, NUM_ASTEROIDS);

        if (check_collision(player, asteroids, NUM_ASTEROIDS)) {
            printf("Game Over! You collided with an asteroid.\n");
            break;
        }

        if (player.collected >= NUM_PLANETS) {
            printf("Congratulations! You've collected all planets!\n");
            break;
        }

        printf("Enter command (w/a/s/d to move): ");
        scanf(" %c", &command);
        move_player(&player, command);
        check_planet_collection(&player, planets, NUM_PLANETS);
    }

    return 0;
}