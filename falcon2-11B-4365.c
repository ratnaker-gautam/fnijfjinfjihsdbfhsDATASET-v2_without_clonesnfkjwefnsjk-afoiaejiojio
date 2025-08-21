//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// constants
#define BULLET_SPEED 10
#define BULLET_WIDTH 3
#define BULLET_HEIGHT 7
#define BULLET_SCORE 50

// structures
typedef struct {
    int x, y;
} point;

// function prototypes
void draw_bullet(int x, int y);
void move_bullet(point *bullet);
int is_collision(point *player, point *bullet);
int is_collision(point *player, point *bullet) {
    // check if the bullet is in the player's hitbox
    if (player->x + BULLET_WIDTH <= bullet->x && player->x >= bullet->x &&
        player->y + BULLET_HEIGHT <= bullet->y && player->y >= bullet->y) {
        return 1;
    }
    return 0;
}

void draw_bullet(int x, int y) {
    // draw the bullet on the screen
    printf("*");
}

void move_bullet(point *bullet) {
    // move the bullet to the right
    bullet->x += BULLET_SPEED;
}

int main() {
    point player = { 50, 50 }; // player's initial position
    point bullet = { 100, 100 }; // bullet's initial position

    // loop forever
    while (1) {
        // move the player and bullet
        move_bullet(&bullet);

        // check if the player and bullet collide
        if (is_collision(&player, &bullet)) {
            printf("Player hit by a bullet!\n");
            // do something to end the game or reset the player's position
        }

        // draw the player and bullet
        printf("Player: (%d, %d)\n", player.x, player.y);
        printf("Bullet: (%d, %d)\n", bullet.x, bullet.y);
        draw_bullet(bullet.x, bullet.y);
    }

    return 0;
}