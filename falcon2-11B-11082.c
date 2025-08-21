//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8

struct ball {
    double x, y, vx, vy, r;
    double mass;
};

int main(void) {
    struct ball balls[10];
    int i;

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        balls[i].x = (rand() % 1000) - 500;
        balls[i].y = (rand() % 1000) - 500;
        balls[i].vx = (rand() % 1000) - 500;
        balls[i].vy = (rand() % 1000) - 500;
        balls[i].r = 5;
        balls[i].mass = 1;
    }

    while (1) {
        for (i = 0; i < 10; i++) {
            if (balls[i].y > 1000) {
                balls[i].vy = -balls[i].vy;
            } else if (balls[i].y < -1000) {
                balls[i].vy = -balls[i].vy;
            }

            balls[i].x += balls[i].vx;
            balls[i].y += balls[i].vy;

            for (int j = i + 1; j < 10; j++) {
                double dx = balls[j].x - balls[i].x;
                double dy = balls[j].y - balls[i].y;
                double r = sqrt(dx * dx + dy * dy);

                if (r < balls[i].r + balls[j].r) {
                    double m = balls[i].mass + balls[j].mass;
                    double v = sqrt(balls[i].vx * balls[i].vx + balls[i].vy * balls[i].vy + balls[j].vx * balls[j].vx + balls[j].vy * balls[j].vy);
                    double k = 6 * m * GRAVITY / r * r;

                    balls[i].vx += k * (balls[j].x - balls[i].x) / r;
                    balls[i].vy += k * (balls[j].y - balls[i].y) / r;

                    balls[j].vx -= k * (balls[i].x - balls[j].x) / r;
                    balls[j].vy -= k * (balls[i].y - balls[j].y) / r;
                }
            }
        }
    }

    return 0;
}