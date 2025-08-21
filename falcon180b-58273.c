//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 4
#define WEATHER_SNOWY 0
#define WEATHER_RAINY 1
#define WEATHER_CLOUDY 2
#define WEATHER_SUNNY 3

int main() {
    int weather_type = WEATHER_SUNNY;
    int days = 0;
    int cloudy_days = 0;
    int rainy_days = 0;
    int snowy_days = 0;
    int sunny_days = 0;

    srand(time(NULL));

    while (days < 365) {
        switch (weather_type) {
            case WEATHER_SUNNY:
                printf("Day %d: The sun is shining brightly.\n", days + 1);
                sunny_days++;
                break;
            case WEATHER_CLOUDY:
                printf("Day %d: The sky is overcast with clouds.\n", days + 1);
                cloudy_days++;
                break;
            case WEATHER_RAINY:
                printf("Day %d: Rain is falling from the sky.\n", days + 1);
                rainy_days++;
                break;
            case WEATHER_SNOWY:
                printf("Day %d: Snowflakes are gently falling.\n", days + 1);
                snowy_days++;
                break;
        }
        days++;
    }

    printf("\nWeather summary for the year:\n");
    printf("Sunny days: %d\n", sunny_days);
    printf("Cloudy days: %d\n", cloudy_days);
    printf("Rainy days: %d\n", rainy_days);
    printf("Snowy days: %d\n", snowy_days);

    return 0;
}