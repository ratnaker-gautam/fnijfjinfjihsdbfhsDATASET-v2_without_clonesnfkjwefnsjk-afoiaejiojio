//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    Point velocity;
    Point acceleration;
} Vehicle;

void init_vehicle(Vehicle *v, int x, int y) {
    v->position.x = x;
    v->position.y = y;
    v->velocity.x = 0;
    v->velocity.y = 0;
    v->acceleration.x = 0;
    v->acceleration.y = 0;
}

void update_vehicle(Vehicle *v, int throttle, int steering) {
    v->acceleration.x = throttle;
    v->acceleration.y = 0;

    float angle = steering * PI / 180;
    v->acceleration.y = v->velocity.x * angle;
    v->acceleration.x = v->velocity.x * cos(angle);

    v->velocity.x += v->acceleration.x;
    v->velocity.y += v->acceleration.y;

    v->position.x += v->velocity.x;
    v->position.y += v->velocity.y;
}

void draw_vehicle(Vehicle *v) {
    int x = v->position.x;
    int y = v->position.y;

    printf("Vehicle: ");
    for (int i = 0; i < 5; i++) {
        printf("-");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Vehicle v;
    init_vehicle(&v, 0, 0);

    int throttle = 0;
    int steering = 0;

    while (1) {
        system("clear");
        draw_vehicle(&v);

        printf("Throttle (0-100): ");
        scanf("%d", &throttle);
        throttle = throttle > 100? 100 : throttle;

        printf("Steering (0-180): ");
        scanf("%d", &steering);
        steering = steering > 180? 180 : steering;

        update_vehicle(&v, throttle, steering);

        usleep(100000);
    }

    return 0;
}