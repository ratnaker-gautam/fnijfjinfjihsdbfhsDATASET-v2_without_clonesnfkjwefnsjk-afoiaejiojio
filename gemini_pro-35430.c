//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: post-apocalyptic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

typedef struct {
    point position;
    int fuel;
    int health;
    int scrap;
} ship;

typedef struct {
    point position;
    int radius;
    int type;
} obstacle;

typedef struct {
    int width;
    int height;
    ship player;
    obstacle obstacles[100];
    int num_obstacles;
} world;

void init_world(world *w) {
    w->width = WIDTH;
    w->height = HEIGHT;

    w->player.position.x = WIDTH / 2;
    w->player.position.y = HEIGHT / 2;
    w->player.fuel = 100;
    w->player.health = 100;
    w->player.scrap = 0;

    w->num_obstacles = 0;
}

void generate_obstacles(world *w) {
    for (int i = 0; i < 100; i++) {
        obstacle o;

        o.position.x = rand() % WIDTH;
        o.position.y = rand() % HEIGHT;
        o.radius = rand() % 10 + 5;
        o.type = rand() % 3;

        w->obstacles[w->num_obstacles++] = o;
    }
}

void draw_world(world *w) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == w->player.position.x && y == w->player.position.y) {
                printf("@");
            } else {
                int found = 0;

                for (int i = 0; i < w->num_obstacles; i++) {
                    obstacle o = w->obstacles[i];

                    if ((x - o.position.x) * (x - o.position.x) + (y - o.position.y) * (y - o.position.y) <= o.radius * o.radius) {
                        switch (o.type) {
                            case 0:
                                printf(".");
                                break;
                            case 1:
                                printf("#");
                                break;
                            case 2:
                                printf("!");
                                break;
                        }

                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf(" ");
                }
            }
        }

        printf("\n");
    }
}

void update_world(world *w) {
    // Update player position
    w->player.position.x += rand() % 3 - 1;
    w->player.position.y += rand() % 3 - 1;

    // Wrap player around the screen
    if (w->player.position.x < 0) {
        w->player.position.x = WIDTH - 1;
    } else if (w->player.position.x >= WIDTH) {
        w->player.position.x = 0;
    }

    if (w->player.position.y < 0) {
        w->player.position.y = HEIGHT - 1;
    } else if (w->player.position.y >= HEIGHT) {
        w->player.position.y = 0;
    }

    // Update fuel
    w->player.fuel--;

    // Update health
    for (int i = 0; i < w->num_obstacles; i++) {
        obstacle o = w->obstacles[i];

        if ((w->player.position.x - o.position.x) * (w->player.position.x - o.position.x) + (w->player.position.y - o.position.y) * (w->player.position.y - o.position.y) <= o.radius * o.radius) {
            w->player.health -= 10;
        }
    }

    // Update scrap
    for (int i = 0; i < w->num_obstacles; i++) {
        obstacle o = w->obstacles[i];

        if ((w->player.position.x - o.position.x) * (w->player.position.x - o.position.x) + (w->player.position.y - o.position.y) * (w->player.position.y - o.position.y) <= o.radius * o.radius) {
            if (o.type == 2) {
                w->player.scrap += 10;
                w->obstacles[i] = w->obstacles[w->num_obstacles - 1];
                w->num_obstacles--;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    world w;

    init_world(&w);
    generate_obstacles(&w);

    while (1) {
        draw_world(&w);
        update_world(&w);

        if (w.player.fuel <= 0) {
            printf("You ran out of fuel!\n");
            break;
        } else if (w.player.health <= 0) {
            printf("You died!\n");
            break;
        } else if (w.player.scrap >= 100) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}