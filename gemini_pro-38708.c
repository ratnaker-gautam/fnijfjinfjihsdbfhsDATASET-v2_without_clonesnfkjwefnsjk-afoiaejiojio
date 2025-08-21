//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int health;
    int attack;
} Entity;

Entity player;
Entity enemies[10];

void init_game() {
    player.position.x = 5;
    player.position.y = 5;
    player.health = 100;
    player.attack = 10;

    for (int i = 0; i < 10; i++) {
        enemies[i].position.x = rand() % MAP_WIDTH;
        enemies[i].position.y = rand() % MAP_HEIGHT;
        enemies[i].health = 50;
        enemies[i].attack = 5;
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (player.position.x == x && player.position.y == y) {
                printf("@");
            } else {
                int found_enemy = 0;
                for (int i = 0; i < 10; i++) {
                    if (enemies[i].position.x == x && enemies[i].position.y == y) {
                        printf("E");
                        found_enemy = 1;
                        break;
                    }
                }
                if (!found_enemy) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player.position.x += dx;
    player.position.y += dy;

    if (player.position.x < 0) {
        player.position.x = 0;
    } else if (player.position.x >= MAP_WIDTH) {
        player.position.x = MAP_WIDTH - 1;
    }

    if (player.position.y < 0) {
        player.position.y = 0;
    } else if (player.position.y >= MAP_HEIGHT) {
        player.position.y = MAP_HEIGHT - 1;
    }
}

void attack_enemy(Entity* enemy) {
    enemy->health -= player.attack;

    if (enemy->health <= 0) {
        enemy->position.x = -1;
        enemy->position.y = -1;
    }
}

void update_enemies() {
    for (int i = 0; i < 10; i++) {
        Entity* enemy = &enemies[i];

        int dx = player.position.x - enemy->position.x;
        int dy = player.position.y - enemy->position.y;

        if (abs(dx) > abs(dy)) {
            if (dx > 0) {
                enemy->position.x++;
            } else {
                enemy->position.x--;
            }
        } else {
            if (dy > 0) {
                enemy->position.y++;
            } else {
                enemy->position.y--;
            }
        }

        if (enemy->position.x == player.position.x && enemy->position.y == player.position.y) {
            attack_enemy(enemy);
        }
    }
}

int main() {
    srand(time(NULL));

    init_game();

    while (player.health > 0) {
        print_map();

        int dx, dy;
        printf("Enter your move (WASD): ");
        scanf(" %c", &dx);

        switch (dx) {
            case 'w':
                dy = -1;
                break;
            case 'a':
                dy = 0;
                dx = -1;
                break;
            case 's':
                dy = 1;
                break;
            case 'd':
                dy = 0;
                dx = 1;
                break;
            default:
                dy = 0;
                dx = 0;
                break;
        }

        move_player(dx, dy);
        update_enemies();

        for (int i = 0; i < 10; i++) {
            Entity* enemy = &enemies[i];

            if (enemy->health <= 0) {
                continue;
            }

            if (enemy->position.x == player.position.x && enemy->position.y == player.position.y) {
                player.health -= enemy->attack;

                if (player.health <= 0) {
                    break;
                }
            }
        }
    }

    if (player.health <= 0) {
        printf("Game over!\n");
    } else {
        printf("You win!\n");
    }

    return 0;
}