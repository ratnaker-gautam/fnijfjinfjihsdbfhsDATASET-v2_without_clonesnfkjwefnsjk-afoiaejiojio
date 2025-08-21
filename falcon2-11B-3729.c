//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point pos;
    int speed;
} ball;

typedef struct {
    int x;
    int y;
} paddle;

int main() {
    srand(time(NULL));

    // Create paddles
    paddle p1 = {0, 0};
    paddle p2 = {0, 0};

    // Create ball
    ball b = {
       .pos = {rand() % 800, rand() % 600},
       .speed = rand() % 5 + 1
    };

    // Game loop
    while (1) {
        // Check collisions
        if (b.pos.x < 0 || b.pos.x > 800 || b.pos.y < 0 || b.pos.y > 600) {
            // Reset ball position
            b.pos.x = rand() % 800;
            b.pos.y = rand() % 600;
        }

        // Move ball
        b.pos.x += b.speed;

        // Move paddles
        if (p1.x == 0) {
            p1.x += 10;
        } else {
            p1.x -= 10;
        }
        if (p2.x == 0) {
            p2.x += 10;
        } else {
            p2.x -= 10;
        }

        // Check for collisions
        if (b.pos.y < p1.y && b.pos.x >= p1.x && b.pos.x <= p1.x + 10) {
            b.speed = -b.speed;
        }
        if (b.pos.y < p2.y && b.pos.x >= p2.x && b.pos.x <= p2.x + 10) {
            b.speed = -b.speed;
        }

        // Draw
        printf("Ball pos: (%d, %d)\n", b.pos.x, b.pos.y);
        printf("Paddle 1 pos: (%d, %d)\n", p1.x, p1.y);
        printf("Paddle 2 pos: (%d, %d)\n", p2.x, p2.y);
        printf("\n");
    }
    return 0;
}