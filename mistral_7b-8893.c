//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    float temperature;
    char condition[20];
} Weather;

void generate_weather(Weather *weather) {
    int random_number = rand() % 5;

    switch (random_number) {
        case 0:
            strcpy(weather->condition, "Sunny");
            weather->temperature = 25.0;
            break;
        case 1:
            strcpy(weather->condition, "Rainy");
            weather->temperature = 15.0;
            break;
        case 2:
            strcpy(weather->condition, "Cloudy");
            weather->temperature = 18.0;
            break;
        case 3:
            strcpy(weather->condition, "Snowy");
            weather->temperature = 5.0;
            break;
        case 4:
            strcpy(weather->condition, "Windy");
            weather->temperature = 10.0;
            break;
        default:
            printf("Error: Unknown weather condition\n");
            exit(1);
    }
}

int main() {
    srand(time(NULL));
    Weather weather;

    for (int i = 0; i < 10; i++) {
        generate_weather(&weather);
        printf("Day %d: %s, %0.1f degrees Celsius\n", i+1, weather.condition, weather.temperature);
    }

    return 0;
}