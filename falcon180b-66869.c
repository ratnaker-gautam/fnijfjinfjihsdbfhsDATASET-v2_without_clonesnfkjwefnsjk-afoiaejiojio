//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DAYS 365

typedef struct {
    int temperature;
    int humidity;
    int precipitation;
} Weather;

Weather generate_weather(int month, int day) {
    Weather weather;
    switch (month) {
        case 1:
        case 2:
        case 3:
            weather.temperature = rand() % 41 - 20;
            weather.humidity = rand() % 101;
            weather.precipitation = rand() % 101;
            break;
        case 4:
        case 5:
        case 6:
            weather.temperature = rand() % 61 - 40;
            weather.humidity = rand() % 101;
            weather.precipitation = rand() % 101;
            break;
        case 7:
        case 8:
        case 9:
            weather.temperature = rand() % 81 - 60;
            weather.humidity = rand() % 101;
            weather.precipitation = rand() % 101;
            break;
        case 10:
        case 11:
        case 12:
            weather.temperature = rand() % 61 - 40;
            weather.humidity = rand() % 101;
            weather.precipitation = rand() % 101;
            break;
    }
    return weather;
}

void print_weather(Weather weather) {
    printf("Temperature: %d°C\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Precipitation: %d%%\n", weather.precipitation);
}

int main() {
    srand(time(NULL));
    int num_days = rand() % MAX_DAYS + 1;
    printf("Weather forecast for the next %d days:\n", num_days);
    for (int i = 1; i <= num_days; i++) {
        Weather weather = generate_weather(rand() % 12 + 1, i);
        print_weather(weather);
    }
    return 0;
}