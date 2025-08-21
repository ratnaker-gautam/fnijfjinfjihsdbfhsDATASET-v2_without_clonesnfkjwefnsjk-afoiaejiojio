//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
};

void print_weather(enum weather weather) {
    switch(weather) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case THUNDERSTORM:
            printf("Thunderstorm\n");
            break;
    }
}

void simulate_weather(int day, enum weather current_weather) {
    if(day == 0) {
        current_weather = SUNNY;
    }

    int random = rand() % 100;

    if(random < 30 && current_weather!= THUNDERSTORM) {
        current_weather = THUNDERSTORM;
    } else if(random < 60 && current_weather!= RAINY) {
        current_weather = RAINY;
    } else if(random < 80 && current_weather!= CLOUDY) {
        current_weather = CLOUDY;
    } else if(random < 90 && current_weather!= SUNNY) {
        current_weather = SUNNY;
    }

    printf("Day %d: ", day);
    print_weather(current_weather);

    if(current_weather == THUNDERSTORM) {
        printf("Severe weather warning!\n");
    }

    simulate_weather(day + 1, current_weather);
}

int main() {
    srand(time(NULL));
    simulate_weather(0, SUNNY);
    return 0;
}