//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 50
#define RADIUS 10

typedef struct {
    double x, y;
    int temp;
} Weather;

void initializeWeather(Weather *weather) {
    for (int i = 0; i < SIZE; i++) {
        weather[i].x = (double) (rand() % SIZE) / SIZE;
        weather[i].y = (double) (rand() % SIZE) / SIZE;
        weather[i].temp = rand() % 100;
    }
}

void printWeather(Weather *weather) {
    for (int i = 0; i < SIZE; i++) {
        printf("(%lf, %lf) Temperature: %d\n", weather[i].x, weather[i].y, weather[i].temp);
    }
}

void wind(Weather *weather) {
    double windX = 0.0, windY = 0.0;
    for (int i = 0; i < SIZE; i++) {
        windX += weather[i].temp / 10.0 * sin(2 * M_PI * i / SIZE);
        windY += weather[i].temp / 10.0 * cos(2 * M_PI * i / SIZE);
    }
    for (int i = 0; i < SIZE; i++) {
        double dx = weather[i].x - SIZE / 2.0;
        double dy = weather[i].y - SIZE / 2.0;
        double dist = sqrt(dx * dx + dy * dy);
        if (dist < RADIUS) {
            weather[i].x -= windX / SIZE * dist;
            weather[i].y -= windY / SIZE * dist;
        }
    }
}

void simulateWeather(Weather *weather) {
    srand(time(NULL));
    initializeWeather(weather);
    int steps = 100;
    for (int i = 0; i < steps; i++) {
        wind(weather);
    }
    printWeather(weather);
}

int main() {
    Weather weather[SIZE];
    simulateWeather(weather);
    return 0;
}