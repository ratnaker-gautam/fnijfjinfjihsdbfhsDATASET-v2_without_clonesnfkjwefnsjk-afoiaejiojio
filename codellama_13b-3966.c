//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
/*
 * Space Adventure - a light-weight C procedural game
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    int health;
    int ammo;
    int score;
} Player;

typedef struct {
    int x;
    int y;
    int type;
} Enemy;

void init_player(Player *player) {
    player->x = WIDTH / 2;
    player->y = HEIGHT / 2;
    player->health = 100;
    player->ammo = 20;
    player->score = 0;
}

void init_enemy(Enemy *enemy) {
    enemy->x = rand() % WIDTH;
    enemy->y = rand() % HEIGHT;
    enemy->type = rand() % 5;
}

void move_player(Player *player, int dir) {
    switch (dir) {
        case 'w':
            player->y--;
            break;
        case 'a':
            player->x--;
            break;
        case 's':
            player->y++;
            break;
        case 'd':
            player->x++;
            break;
    }

    if (player->x < 0) player->x = 0;
    if (player->x >= WIDTH) player->x = WIDTH - 1;
    if (player->y < 0) player->y = 0;
    if (player->y >= HEIGHT) player->y = HEIGHT - 1;
}

void shoot(Player *player) {
    if (player->ammo > 0) {
        player->ammo--;
        printf("You shoot with your laser gun!\n");
    } else {
        printf("You don't have any ammo!\n");
    }
}

void encounter(Player *player, Enemy *enemy) {
    if (enemy->type == 0) {
        printf("You encounter a basic enemy!\n");
        player->health -= 10;
    } else if (enemy->type == 1) {
        printf("You encounter a tough enemy!\n");
        player->health -= 20;
    } else if (enemy->type == 2) {
        printf("You encounter a boss enemy!\n");
        player->health -= 30;
    } else if (enemy->type == 3) {
        printf("You encounter a super boss enemy!\n");
        player->health -= 40;
    } else if (enemy->type == 4) {
        printf("You encounter a final boss enemy!\n");
        player->health -= 50;
    }
}

void game_over(Player *player) {
    printf("Game over!\n");
    printf("Your score is %d\n", player->score);
    exit(0);
}

int main() {
    srand(time(NULL));

    Player player;
    init_player(&player);

    Enemy enemy;
    init_enemy(&enemy);

    while (1) {
        // Display the game board
        system("clear");
        printf("Score: %d\n", player.score);
        printf("Health: %d\n", player.health);
        printf("Ammo: %d\n", player.ammo);
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == player.x && y == player.y) {
                    printf("@");
                } else if (x == enemy.x && y == enemy.y) {
                    printf("E");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Get player input
        char input = getchar();
        if (input == 'w' || input == 'a' || input == 's' || input == 'd') {
            move_player(&player, input);
        } else if (input == ' ') {
            shoot(&player);
        }

        // Check for collisions
        if (player.x == enemy.x && player.y == enemy.y) {
            encounter(&player, &enemy);
        }

        // Check for game over
        if (player.health <= 0) {
            game_over(&player);
        }
    }

    return 0;
}