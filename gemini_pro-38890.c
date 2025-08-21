//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define dist(x1, y1, x2, y2) hypot(x2-x1, y2-y1)

typedef struct {
    double x, y;
    double theta;
    double speed;
} Spaceship;

int init(Spaceship *ship, int n) {
    ship[n].x = (double)(rand()/(double)RAND_MAX-0.5)*780;
    ship[n].y = (double)(rand()/(double)RAND_MAX-0.5)*580;
    ship[n].theta = (double)(rand()/(double)RAND_MAX-0.5)*2*3.1415926;
    ship[n].speed = 100.0*(double)(rand()/(double)RAND_MAX);
    return 0;
}

int update(Spaceship *ship) {
    ship->x += cos(ship->theta)*ship->speed;
    ship->y += sin(ship->theta)*ship->speed;
    ship->x = fmod(ship->x, 780.0);
    ship->y = fmod(ship->y, 580.0);
    return 1;
}

int main(int argc, char argv[]) {
    int n;
    printf("Enter number of spaceships to be generated (between 1 and 100): ");
    scanf("%d", &n);
    if (n < 1 || n > 100) {
        printf("Invalid number of spaceships! Must be between 1 and 100.\n");
        return 1;
    }
    srand(time(NULL));
    Spaceship ship[n];
    int i, j;
    for (i = 0; i < n; i++) {
        init(ship, i);
    }
    for (i = 0; i < 1000; i++) {
        for (j = 0; j < n; j++) {
            printf("Spaceship %d at coordinates (%.2f, %.2f) with theta %.2f and speed %.2f.\n", j+1, ship[j].x, ship[j].y, ship[j].theta, ship[j].speed);
        }
        printf("\n");
        for (j = 0; j < n; j++) {
            update(ship + j);
        }
        double min = 100000.0;
        int cn = -1;
        for (j = 0; j < n; j++) {
            for (int k = j+1; k < n; k++) {
                double d = dist(ship[j].x, ship[j].y, ship[k].x, ship[k].y);
                if (d < min) {
                    min = d;
                    cn = j;
                }
            }
        }
        if (cn >= 0) {
            printf("Spaceship %d is closest to another spaceship!\n", cn+1);
        }
    }
    return 0;
}