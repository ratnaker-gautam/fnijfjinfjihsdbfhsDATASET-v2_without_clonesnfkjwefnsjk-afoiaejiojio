//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10

typedef struct {
    int x;
    int y;
    char symbol;
} Point;

typedef struct {
    Point location;
    int health;
} Enemy;

void initialize_enemies(Enemy enemies[MAX_ENEMIES]) {
    int i;
    for (i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].location.x = rand() % 20;
        enemies[i].location.y = rand() % 10;
        enemies[i].health = rand() % 10 + 1;
    }
}

void print_enemies(Enemy enemies[MAX_ENEMIES]) {
    int i;
    for (i = 0; i < MAX_ENEMIES; i++) {
        printf("Enemy %d: (%d,%d) Health: %d\n", i+1, enemies[i].location.x, enemies[i].location.y, enemies[i].health);
    }
}

void attack_enemy(Enemy* enemy, int damage) {
    enemy->health -= damage;
    if (enemy->health <= 0) {
        printf("Enemy %d has been defeated!\n", enemy->location.x);
    }
}

int main() {
    srand(time(NULL));
    Enemy enemies[MAX_ENEMIES];
    initialize_enemies(enemies);
    print_enemies(enemies);

    int player_x = 0;
    int player_y = 0;
    char player_symbol = '@';

    while (1) {
        system("clear");
        printf("You are in a medieval castle. Defeat all the enemies to win!\n");
        printf("Enemies:\n");
        print_enemies(enemies);
        printf("Player: (%d,%d)\n", player_x, player_y);

        char move;
        scanf(" %c", &move);

        switch (move) {
            case 'w':
                player_y--;
                break;
            case's':
                player_y++;
                break;
            case 'a':
                player_x--;
                break;
            case 'd':
                player_x++;
                break;
            default:
                printf("Invalid move.\n");
        }

        int enemy_index = -1;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].location.x == player_x && enemies[i].location.y == player_y) {
                enemy_index = i;
                break;
            }
        }

        if (enemy_index!= -1) {
            printf("You have encountered an enemy!\n");
            int attack_damage = rand() % 10 + 1;
            attack_enemy(&enemies[enemy_index], attack_damage);
        }
    }

    return 0;
}