//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define BOT_RADIUS 0.1

#define BOT_SPEED 0.1
#define BOT_TURN_SPEED 0.05
#define BOT_MAX_SPEED 0.3

#define BOT_ACCELERATION 0.2
#define BOT_DECELERATION 0.3

#define MAX_DISTANCE 10.0

typedef struct {
    double x, y, theta;
} bot_t;

bot_t bot;

void bot_move(double distance) {
    double dx = cos(bot.theta) * distance;
    double dy = sin(bot.theta) * distance;

    bot.x += dx;
    bot.y += dy;

    if (sqrt(pow(bot.x - 0.5, 2) + pow(bot.y - 0.5, 2)) > 0.5) {
        bot.theta += PI;
    }

    if (sqrt(pow(bot.x - 0.5, 2) + pow(bot.y - 0.5, 2)) < 0.2) {
        bot.theta -= PI;
    }

    if (sqrt(pow(bot.x - 0.5, 2) + pow(bot.y - 0.5, 2)) > 0.3) {
        bot.theta += PI;
    }
}

void bot_turn(double angle) {
    bot.theta += angle;
}

void bot_accelerate() {
    bot.theta += PI / 2;
}

void bot_decelerate() {
    bot.theta -= PI / 2;
}

int main() {
    srand(time(NULL));

    bot.x = 0.5;
    bot.y = 0.5;
    bot.theta = 0.0;

    int i;

    for (i = 0; i < 100; i++) {
        bot_turn(BOT_TURN_SPEED);
        bot_move(BOT_SPEED);
    }

    return 0;
}