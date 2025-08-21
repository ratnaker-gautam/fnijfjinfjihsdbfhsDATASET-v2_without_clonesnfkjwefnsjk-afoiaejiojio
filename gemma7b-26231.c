//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_RAIN_PELLETS 100

typedef struct RainPellet {
    int x, y;
    int direction;
    int speed;
} RainPellet;

RainPellet pellets[NUM_RAIN_PELLETS];

void simulateWeather() {
    for (int i = 0; i < NUM_RAIN_PELLETS; i++) {
        pellets[i].x++;
        pellets[i].y++;
        switch (pellets[i].direction) {
            case 0:
                pellets[i].y++;
                break;
            case 1:
                pellets[i].x++;
                pellets[i].y++;
                break;
            case 2:
                pellets[i].x++;
                break;
            case 3:
                pellets[i].y--;
                break;
            default:
                break;
        }

        if (pellets[i].x > 80 || pellets[i].x < 0) {
            pellets[i].direction = (pellets[i].direction + 1) % 4;
        }

        if (pellets[i].y > 60 || pellets[i].y < 0) {
            pellets[i].direction = (pellets[i].direction + 1) % 4;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_RAIN_PELLETS; i++) {
        pellets[i].x = rand() % 80;
        pellets[i].y = rand() % 60;
        pellets[i].direction = rand() % 4;
        pellets[i].speed = rand() % 5;
    }

    simulateWeather();

    for (int i = 0; i < NUM_RAIN_PELLETS; i++) {
        printf("Pellet (%d, %d) direction %d, speed %d\n", pellets[i].x, pellets[i].y, pellets[i].direction, pellets[i].speed);
    }

    return 0;
}