//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: immersive
/*
 * Rogue-like Game with Procedural Generation in C
 *
 * This program generates a random map and allows the player to move around
 * and interact with the environment. The map is procedurally generated
 * using a random number generator, and the player's movements are
 * determined by keyboard input.
 *
 * The program also includes a simple game engine that handles the
 * movement of the player and the enemies, as well as the collision
 * detection and the game over condition.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAP_SIZE WIDTH * HEIGHT
#define MAX_ENEMIES 10

typedef struct {
    int x;
    int y;
    int health;
    int damage;
} Enemy;

typedef struct {
    int x;
    int y;
    int health;
    int max_health;
    int damage;
} Player;

int map[MAP_SIZE];
Enemy enemies[MAX_ENEMIES];
Player player;

void init_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        map[i] = rand() % 2;
    }
}

void init_player() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.health = 100;
    player.max_health = 100;
    player.damage = 5;
}

void init_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy enemy;
        enemy.x = rand() % WIDTH;
        enemy.y = rand() % HEIGHT;
        enemy.health = rand() % 100 + 1;
        enemy.damage = rand() % 5 + 1;
        enemies[i] = enemy;
    }
}

void display_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        if (map[i] == 0) {
            printf(".");
        } else {
            printf("#");
        }
        if ((i + 1) % WIDTH == 0) {
            printf("\n");
        }
    }
}

void display_player() {
    printf("P");
}

void display_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy enemy = enemies[i];
        printf("E");
    }
}

void move_player(int direction) {
    switch (direction) {
        case 'w':
            player.y--;
            break;
        case 's':
            player.y++;
            break;
        case 'a':
            player.x--;
            break;
        case 'd':
            player.x++;
            break;
    }
    if (player.x < 0) {
        player.x = 0;
    } else if (player.x >= WIDTH) {
        player.x = WIDTH - 1;
    }
    if (player.y < 0) {
        player.y = 0;
    } else if (player.y >= HEIGHT) {
        player.y = HEIGHT - 1;
    }
}

void move_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy enemy = enemies[i];
        int new_x = enemy.x + rand() % 3 - 1;
        int new_y = enemy.y + rand() % 3 - 1;
        if (new_x < 0) {
            new_x = 0;
        } else if (new_x >= WIDTH) {
            new_x = WIDTH - 1;
        }
        if (new_y < 0) {
            new_y = 0;
        } else if (new_y >= HEIGHT) {
            new_y = HEIGHT - 1;
        }
        enemy.x = new_x;
        enemy.y = new_y;
    }
}

void check_collision() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy enemy = enemies[i];
        if (enemy.x == player.x && enemy.y == player.y) {
            player.health -= enemy.damage;
            if (player.health <= 0) {
                printf("You have died.\n");
                exit(0);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_map();
    init_player();
    init_enemies();
    while (1) {
        display_map();
        display_player();
        display_enemies();
        printf("Health: %d/%d\n", player.health, player.max_health);
        char input = getchar();
        switch (input) {
            case 'w':
            case 's':
            case 'a':
            case 'd':
                move_player(input);
                check_collision();
                break;
            case 'q':
                exit(0);
                break;
        }
        move_enemies();
        sleep(1);
        system("clear");
    }
    return 0;
}