//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 80
#define RAIN_CHANCE 10
#define SNOW_CHANCE 5
#define SUNNY_CHANCE 75
#define MAX_RAIN 10
#define MAX_SNOW 5

enum weather {
    sunny,
    cloudy,
    rainy,
    snowy
};

void draw_weather(enum weather weather) {
    switch(weather) {
        case sunny:
            printf("+---+");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+   +");
            }
            printf("+   +\n");
            break;
        case cloudy:
            printf("+   +");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+  * +");
            }
            printf("+   +\n");
            break;
        case rainy:
            printf("+   +");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+ * *+");
            }
            printf("+   +\n");
            break;
        case snowy:
            printf("+   +");
            for(int i=1; i<WIDTH-1; i++) {
                printf("+ * *+");
            }
            printf("+   +\n");
            break;
    }
}

void simulate_weather(int height, int width, int rain_chance, int snow_chance, int sunny_chance) {
    srand(time(NULL));

    enum weather weather = sunny;
    for(int i=0; i<height; i++) {
        int chance = rand() % 100;

        if(chance <= rain_chance && weather!= rainy) {
            weather = rainy;
        } else if(chance <= snow_chance && weather!= snowy) {
            weather = snowy;
        } else if(chance <= sunny_chance && weather!= sunny) {
            weather = sunny;
        }

        draw_weather(weather);
    }
}

int main() {
    int height = HEIGHT;
    int width = WIDTH;

    simulate_weather(height, width, RAIN_CHANCE, SNOW_CHANCE, SUNNY_CHANCE);

    return 0;
}