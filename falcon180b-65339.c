//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum Weather {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM,
    SNOWY
};

void print_weather(enum Weather weather) {
    switch (weather) {
        case SUNNY:
            printf("It's a beautiful, sunny day!\n");
            break;
        case CLOUDY:
            printf("The sky is covered with clouds.\n");
            break;
        case RAINY:
            printf("It's raining outside.\n");
            break;
        case THUNDERSTORM:
            printf("There's a thunderstorm brewing.\n");
            break;
        case SNOWY:
            printf("It's snowing!\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    int days = 30;
    enum Weather weather;

    for (int i = 0; i < days; i++) {
        weather = rand() % 5;
        print_weather(weather);
        printf("Tomorrow's forecast: ");
        switch (weather) {
            case SUNNY:
                if (rand() % 2 == 1) {
                    printf("Sunny\n");
                } else {
                    printf("Cloudy\n");
                }
                break;
            case CLOUDY:
                if (rand() % 2 == 1) {
                    printf("Rainy\n");
                } else {
                    printf("Cloudy\n");
                }
                break;
            case RAINY:
                if (rand() % 2 == 1) {
                    printf("Thunderstorm\n");
                } else {
                    printf("Rainy\n");
                }
                break;
            case THUNDERSTORM:
                printf("Rainy\n");
                break;
            case SNOWY:
                printf("Snowy\n");
                break;
        }
        printf("\n");
    }

    return 0;
}