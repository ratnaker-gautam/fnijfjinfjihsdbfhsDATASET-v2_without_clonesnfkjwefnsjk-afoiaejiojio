//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
};

enum weather current_weather = SUNNY;

void draw_weather(enum weather weather) {
    switch (weather) {
        case SUNNY:
            printf("☀️");
            break;
        case CLOUDY:
            printf("☁️");
            break;
        case RAINY:
            printf("🌧");
            break;
        case SNOWY:
            printf("❄️");
            break;
    }
}

int main() {
    srand(time(NULL));

    int weather_duration = rand() % 10 + 1; // Weather lasts between 1 and 10 days
    int weather_interval = rand() % 5 + 1; // Weather changes every 1 to 5 minutes

    while (1) {
        system("clear");
        printf("Current weather: ");
        draw_weather(current_weather);
        printf("\n");

        int i, j;
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (current_weather == SUNNY) {
                    printf("🌞");
                } else if (current_weather == CLOUDY) {
                    printf("☁️");
                } else if (current_weather == RAINY) {
                    printf("🌧");
                } else if (current_weather == SNOWY) {
                    printf("❄️");
                }
            }
        }

        fflush(stdout);
        sleep(weather_interval);

        if (weather_duration == 0) {
            current_weather = (enum weather) rand() % 4;
            weather_duration = rand() % 10 + 1;
        }

        weather_duration--;
    }

    return 0;
}