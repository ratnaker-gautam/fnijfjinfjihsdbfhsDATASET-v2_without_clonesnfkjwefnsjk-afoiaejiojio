//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS_PER_DAY 24
#define NUM_MINUTES_PER_HOUR 60
#define NUM_SECONDS_PER_MINUTE 60
#define NUM_SECONDS_PER_HOUR (NUM_MINUTES_PER_HOUR * NUM_SECONDS_PER_MINUTE)
#define NUM_SECONDS_PER_DAY (NUM_HOURS_PER_DAY * NUM_SECONDS_PER_HOUR)

enum {
    CLEAR_SKY,
    FEW_CLOUDS,
    SCATTERED_CLOUDS,
    BROKEN_CLOUDS,
    SHOWER_RAIN,
    RAIN,
    THUNDERSTORM,
    SNOW,
    MIST,
    SMOG,
    SANDSTORM,
    ASH_CLOUD,
    SQUALL,
    TORNADO
};

struct Weather {
    enum {
        SUNNY,
        CLOUDY,
        RAINY,
        SNOWY
    } type;
    int temperature;
};

void print_weather(struct Weather weather) {
    switch (weather.type) {
        case SUNNY:
            printf("The sun is shining and the birds are singing!\n");
            break;
        case CLOUDY:
            printf("The sky is covered in clouds.\n");
            break;
        case RAINY:
            printf("It's raining cats and dogs!\n");
            break;
        case SNOWY:
            printf("It's a winter wonderland!\n");
            break;
    }
}

void print_weather_forecast(struct Weather *forecast, int num_days) {
    for (int i = 0; i < num_days; i++) {
        printf("Day %d:\n", i + 1);
        print_weather(forecast[i]);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct Weather forecast[NUM_DAYS];

    for (int i = 0; i < NUM_DAYS; i++) {
        forecast[i].type = rand() % 4;
        switch (forecast[i].type) {
            case 0: // SUNNY
                forecast[i].temperature = rand() % 31 + 20;
                break;
            case 1: // CLOUDY
                forecast[i].temperature = rand() % 21 + 10;
                break;
            case 2: // RAINY
                forecast[i].temperature = rand() % 16 + 5;
                break;
            case 3: // SNOWY
                forecast[i].temperature = rand() % 11 + -5;
                break;
        }
    }

    print_weather_forecast(forecast, NUM_DAYS);

    return 0;
}