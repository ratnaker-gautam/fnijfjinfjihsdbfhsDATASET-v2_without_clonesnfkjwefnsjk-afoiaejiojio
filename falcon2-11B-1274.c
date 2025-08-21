//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

const float GRAVITY = 9.8;
const float MOVEMENT_SPEED = 10.0;
const float JUMP_SPEED = 20.0;
const float AIR_DRAG = 0.9;
const float WALL_DISTANCE = 100.0;

struct player {
    float x;
    float y;
    float velocity_x;
    float velocity_y;
    float jump_count;
    float time_since_jump;
};

struct player player;

void handle_key_input(int key) {
    switch (key) {
        case 'w':
            player.velocity_y += JUMP_SPEED;
            break;
        case 'a':
            player.velocity_x -= MOVEMENT_SPEED;
            break;
        case 'd':
            player.velocity_x += MOVEMENT_SPEED;
            break;
        case's':
            player.velocity_y -= JUMP_SPEED;
            break;
        case'space':
            player.velocity_y -= JUMP_SPEED;
            player.jump_count++;
            player.time_since_jump = 0.0;
            break;
    }
}

void update_player_position() {
    player.velocity_y += GRAVITY;
    if (player.jump_count > 0) {
        player.velocity_y -= AIR_DRAG;
    }
    player.x += player.velocity_x;
    player.y += player.velocity_y;
    if (player.x < -WALL_DISTANCE || player.x > WALL_DISTANCE) {
        player.velocity_x *= -1;
    }
    if (player.y < -WALL_DISTANCE || player.y > WALL_DISTANCE) {
        player.velocity_y *= -1;
    }
}

int main() {
    player.x = 0.0;
    player.y = 0.0;
    player.velocity_x = 0.0;
    player.velocity_y = 0.0;
    player.jump_count = 0;
    player.time_since_jump = 0.0;

    while (1) {
        printf("Position: (%f, %f)\n", player.x, player.y);
        printf("Velocity: (%f, %f)\n", player.velocity_x, player.velocity_y);
        handle_key_input(getchar());
        update_player_position();
        usleep(10000);
    }

    return 0;
}