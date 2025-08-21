//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_BALLS 10

typedef struct {
    int x, y;
    float vx, vy;
} Ball;

Ball balls[NUM_BALLS];

void init() {
    int i;
    for (i = 0; i < NUM_BALLS; i++) {
        balls[i].x = WIDTH / 2 + rand() % (WIDTH / 2);
        balls[i].y = HEIGHT / 2 + rand() % (HEIGHT / 2);
        balls[i].vx = 2 * (rand() % 2 == 0 ? -1 : 1);
        balls[i].vy = -5 + (rand() % 3);
    }
}

void draw() {
    int i;
    for (i = 0; i < NUM_BALLS; i++) {
        printf("%c", balls[i].x > 0 && balls[i].x < WIDTH && balls[i].y > 0 && balls[i].y < HEIGHT ? '#' : ' ');
        balls[i].x += balls[i].vx;
        balls[i].y += balls[i].vy;

        if (balls[i].y > HEIGHT) {
            balls[i].y = 0;
            balls[i].vy = -abs(balls[i].vy);
        }

        if (balls[i].x > WIDTH) balls[i].x = 0;
        if (balls[i].x < 0) balls[i].x = WIDTH;

        if (balls[i].x < (WIDTH / 2 - 2) || balls[i].x > (WIDTH / 2 + 2)) {
            balls[i].vx = -balls[i].vx;
        }

        if (balls[i].y < (HEIGHT / 2 - 2) || balls[i].y > (HEIGHT / 2 + 2)) {
            balls[i].vy = -balls[i].vy;
        }
    }

    printf("\n");
}

int main() {
    srand(time(NULL));
    init();

    int i;
    for (i = 0; i < 100; i++) {
        system("clear"); // or cls on Windows
        draw();
        usleep(10000); // sleep for 10ms
    }

    return 0;
}