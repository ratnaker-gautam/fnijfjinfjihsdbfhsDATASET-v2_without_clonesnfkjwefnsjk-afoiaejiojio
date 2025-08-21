//LLAMA2-13B DATASET v1.0 Category: Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define GALAXY_WIDTH 1000
#define GALAXY_HEIGHT 1000
#define PLANET_COUNT 100
#define ASTEROID_COUNT 50
#define ALIEN_COUNT 20

typedef struct {
    int x;
    int y;
    int size;
    int type;
} planet_t;

typedef struct {
    int x;
    int y;
    int size;
    int type;
} asteroid_t;

typedef struct {
    int x;
    int y;
    int size;
    int type;
} alien_t;

planet_t planets[PLANET_COUNT];
asteroid_t asteroids[ASTEROID_COUNT];
alien_t aliens[ALIEN_COUNT];

void generate_galaxy(void);
void draw_galaxy(void);
void update_galaxy(void);
void handle_input(void);

int main(void) {
    srand(time(NULL));
    generate_galaxy();
    draw_galaxy();
    update_galaxy();
    while (1) {
        handle_input();
    }
    return 0;
}

void generate_galaxy(void) {
    int i;
    for (i = 0; i < PLANET_COUNT; i++) {
        planets[i].x = rand() % GALAXY_WIDTH;
        planets[i].y = rand() % GALAXY_HEIGHT;
        planets[i].size = rand() % 10 + 1;
        planets[i].type = (rand() % 2) ? 1 : 0; // 0 for rocky, 1 for gas giant
    }
    for (i = 0; i < ASTEROID_COUNT; i++) {
        asteroids[i].x = rand() % GALAXY_WIDTH;
        asteroids[i].y = rand() % GALAXY_HEIGHT;
        asteroids[i].size = rand() % 5 + 1;
    }
    for (i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = rand() % GALAXY_WIDTH;
        aliens[i].y = rand() % GALAXY_HEIGHT;
        aliens[i].size = rand() % 5 + 1;
    }
}

void draw_galaxy(void) {
    int i;
    for (i = 0; i < PLANET_COUNT; i++) {
        printf("P%d: %d, %d, %d\n", i, planets[i].x, planets[i].y, planets[i].size);
    }
    for (i = 0; i < ASTEROID_COUNT; i++) {
        printf("A%d: %d, %d, %d\n", i, asteroids[i].x, asteroids[i].y, asteroids[i].size);
    }
    for (i = 0; i < ALIEN_COUNT; i++) {
        printf("A%d: %d, %d, %d\n", i, aliens[i].x, aliens[i].y, aliens[i].size);
    }
}

void update_galaxy(void) {
    int i;
    for (i = 0; i < PLANET_COUNT; i++) {
        if (planets[i].type == 1) {
            // gas giant, move it around randomly
            planets[i].x += (rand() % 10) - 5;
            planets[i].y += (rand() % 10) - 5;
        } else {
            // rocky, move it around based on player input
            if (planets[i].x < 100) {
                planets[i].x++;
            } else if (planets[i].x > GALAXY_WIDTH - 100) {
                planets[i].x--;
            }
            if (planets[i].y < 100) {
                planets[i].y++;
            } else if (planets[i].y > GALAXY_HEIGHT - 100) {
                planets[i].y--;
            }
        }
    }
    for (i = 0; i < ASTEROID_COUNT; i++) {
        asteroids[i].x += (rand() % 5) - 2;
        asteroids[i].y += (rand() % 5) - 2;
    }
    for (i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x += (rand() % 5) - 2;
        aliens[i].y += (rand() % 5) - 2;
    }
}

void handle_input(void) {
    int input;
    printf("Enter a direction (n, s, e, w): ");
    scanf("%d", &input);
    switch (input) {
        case 1: // north
            planets[0].y += 5;
            break;
        case 2: // south
            planets[0].y -= 5;
            break;
        case 3: // east
            planets[0].x += 5;
            break;
        case 4: // west
            planets[0].x -= 5;
            break;
        default:
            break;
    }
}