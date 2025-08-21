//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double ax;
    double ay;
} Planet;

void initPlanets(Planet *p, int numPlanets) {
    int i;
    for(i = 0; i < numPlanets; i++) {
        p[i].x = rand() % 800 - 400;
        p[i].y = rand() % 600 - 300;
        p[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        p[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        p[i].ax = 0;
        p[i].ay = 0;
    }
}

void updatePlanet(Planet *p, int numPlanets) {
    int i;
    for(i = 0; i < numPlanets; i++) {
        p[i].ax = 0;
        p[i].ay = 0;
        if(p[i].x < 0) {
            p[i].ax = 5;
        } else if(p[i].x > 799) {
            p[i].ax = -5;
        }
        if(p[i].y < 0) {
            p[i].ay = 5;
        } else if(p[i].y > 599) {
            p[i].ay = -5;
        }
        p[i].vx += p[i].ax;
        p[i].vy += p[i].ay;
        p[i].x += p[i].vx;
        p[i].y += p[i].vy;
    }
}

void drawPlanets(Planet *p, int numPlanets) {
    int i;
    for(i = 0; i < numPlanets; i++) {
        printf("%.2f,%.2f ", p[i].x, p[i].y);
    }
}

int main() {
    srand(time(NULL));
    Planet planets[10];
    initPlanets(planets, 10);
    int numPlanets = 10;
    while(1) {
        system("clear");
        updatePlanet(planets, numPlanets);
        drawPlanets(planets, numPlanets);
        printf("\n");
        sleep(1);
    }
    return 0;
}