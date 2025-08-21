//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    int speed;
} Ship;

typedef struct {
    int x;
    int y;
} Bullet;

typedef struct {
    int x;
    int y;
    int health;
} Alien;

typedef struct {
    int x;
    int y;
    int score;
} Player;

int main() {
    srand(time(NULL));

    // Initialize ship
    Ship ship = {.pos = {.x = 100,.y = 100},.speed = 5};

    // Initialize bullets
    Bullet bullet = {.x = ship.pos.x,.y = ship.pos.y};

    // Initialize aliens
    Alien alien = {.x = rand() % 800,.y = 0,.health = 10};

    // Initialize player
    Player player = {.x = 100,.y = 100,.score = 0};

    // Game loop
    while (1) {
        // Move ship
        ship.pos.x += ship.speed;

        // Move aliens
        alien.y += 1;

        // Check collisions
        if (ship.pos.x < 0 || ship.pos.x > 800 || ship.pos.y < 0 || ship.pos.y > 600) {
            printf("Game over!\n");
            break;
        }

        if (alien.y > 600) {
            printf("You win!\n");
            break;
        }

        // Check bullet collisions with aliens
        if (ship.pos.x < alien.x && ship.pos.x + 20 > alien.x && ship.pos.y < alien.y + 20 && ship.pos.y + 20 > alien.y) {
            printf("Alien killed!\n");
            alien.health -= 1;
        }

        // Check player collisions with aliens
        if (player.x < alien.x && player.x + 20 > alien.x && player.y < alien.y + 20 && player.y + 20 > alien.y) {
            printf("Player killed!\n");
            break;
        }

        // Check if alien health is 0
        if (alien.health <= 0) {
            printf("Alien destroyed!\n");
            alien.x = rand() % 800;
            alien.y = 0;
        }

        // Check if bullet hits alien
        if (ship.pos.x + 20 > alien.x && ship.pos.x + 20 < alien.x + 20 && ship.pos.y + 20 > alien.y && ship.pos.y + 20 < alien.y + 20) {
            printf("Bullet hit!\n");
            bullet.x = ship.pos.x;
            bullet.y = ship.pos.y;
        }

        // Move bullet
        bullet.x += 5;

        // Check if bullet is off screen
        if (bullet.x < 0 || bullet.x > 800 || bullet.y < 0 || bullet.y > 600) {
            printf("Bullet destroyed!\n");
            bullet.x = ship.pos.x;
            bullet.y = ship.pos.y;
        }

        // Move player
        player.x += 5;

        // Check if player is off screen
        if (player.x < 0 || player.x > 800 || player.y < 0 || player.y > 600) {
            printf("Player killed!\n");
            break;
        }

        // Increase player score
        player.score += 1;

        // Print game state
        printf("Score: %d\n", player.score);
        printf("Ship: %d, %d\n", ship.pos.x, ship.pos.y);
        printf("Bullet: %d, %d\n", bullet.x, bullet.y);
        printf("Alien: %d, %d, %d\n", alien.x, alien.y, alien.health);
        printf("Player: %d, %d\n", player.x, player.y);
        printf("\n");
    }

    return 0;
}