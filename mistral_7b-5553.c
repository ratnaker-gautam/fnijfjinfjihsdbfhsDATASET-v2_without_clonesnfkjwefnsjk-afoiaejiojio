//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WX_COUNT 5
typedef enum Weather { SUN, CLOUD, RAIN, SNOW, THUNDER } Weather;

struct WeatherData {
    int temperature;
    Weather weather;
};

void generate_weather(struct WeatherData *wx_data) {
    int rand_num;
    time_t now;

    time(&now);

    rand_num = rand() % 5;

    switch (rand_num) {
        case 0:
            wx_data->weather = SUN;
            wx_data->temperature = rand() % 30 + 20;
            break;
        case 1:
            wx_data->weather = CLOUD;
            wx_data->temperature = rand() % 25 + 15;
            break;
        case 2:
            wx_data->weather = RAIN;
            wx_data->temperature = rand() % 20 + 10;
            break;
        case 3:
            wx_data->weather = SNOW;
            wx_data->temperature = rand() % 15 + 5;
            break;
        case 4:
            wx_data->weather = THUNDER;
            wx_data->temperature = rand() % 25 + 15;
            break;
    }
}

void print_weather(struct WeatherData *wx_data) {
    switch (wx_data->weather) {
        case SUN:
            printf("Sunny day with %d degrees Celsius.\n", wx_data->temperature);
            break;
        case CLOUD:
            printf("Cloudy day with %d degrees Celsius.\n", wx_data->temperature);
            break;
        case RAIN:
            printf("Rainy day with %d degrees Celsius.\n", wx_data->temperature);
            break;
        case SNOW:
            printf("Snowy day with %d degrees Celsius.\n", wx_data->temperature);
            break;
        case THUNDER:
            printf("Thunderstorm day with %d degrees Celsius.\n", wx_data->temperature);
            break;
    }
}

int main() {
    struct WeatherData wx_data[WX_COUNT];
    int i;

    srand(time(NULL));

    for (i = 0; i < WX_COUNT; i++) {
        generate_weather(&wx_data[i]);
        print_weather(&wx_data[i]);
        printf("\n");
    }

    return EXIT_SUCCESS;
}