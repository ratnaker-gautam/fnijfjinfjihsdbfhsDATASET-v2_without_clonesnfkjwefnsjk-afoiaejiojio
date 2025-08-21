//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define RAIN_PROBABILITY 0.2
#define SUN_PROBABILITY 0.5
#define CLOUD_PROBABILITY 0.3

enum weather {
    SUN = 0,
    CLOUD = 1,
    RAIN = 2
};

void draw_weather(char weather) {
    switch(weather) {
        case SUN:
            printf("+---+");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+   +");
            }
            printf("+   +\n");
            break;
        case CLOUD:
            printf("+   +");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+   +");
            }
            printf("+   +\n");
            break;
        case RAIN:
            printf("+   +");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+   +");
            }
            printf("+   +\n");
            break;
    }
}

void simulate_weather() {
    srand(time(NULL));
    int weather;
    for(int i=0; i<HEIGHT; i++) {
        weather = rand() % 3;
        draw_weather(weather);
    }
}

int main() {
    simulate_weather();
    return 0;
}