//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DAYS 7
#define TEMP_MIN -10
#define TEMP_MAX 40
#define RAIN_CHANCE 30 // percentage chance of rain
#define WIND_CHANCE 20 // percentage chance of wind

typedef struct {
    int temperature;       // temperature in degree Celsius
    int rain;             // 1 if rains, 0 otherwise
    int wind;             // 1 if windy, 0 otherwise
} Weather;

void generateWeather(Weather *w) {
    w->temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
    w->rain = (rand() % 100 < RAIN_CHANCE) ? 1 : 0;
    w->wind = (rand() % 100 < WIND_CHANCE) ? 1 : 0;
}

void displayWeather(Weather w, int day) {
    printf("Day %d:\n", day);
    printf("Temperature: %d°C\n", w.temperature);
    if (w.rain) {
        printf("Rain: Yes! Don't forget your umbrella!\n");
    } else {
        printf("Rain: No rain today. Enjoy the sunshine!\n");
    }

    if (w.wind) {
        printf("Wind: It's a breezy day!\n");
    } else {
        printf("Wind: Calm days ahead!\n");
    }
    printf("-------------------------------------\n");
}

void simulateWeatherForecast() {
    Weather weekWeather[DAYS];
    // Seed the random number generator
    srand(time(NULL));

    printf("~~~ Magical Weather Forecast for the Next Week ~~~\n");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        generateWeather(&weekWeather[i]);
        displayWeather(weekWeather[i], i + 1);
        sleep(1); // simulate a pause for a realistic forecast feel
    }
    
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("Thank you for checking the weather! Stay magical!\n");
}

int main() {
    simulateWeatherForecast();
    return 0;
}