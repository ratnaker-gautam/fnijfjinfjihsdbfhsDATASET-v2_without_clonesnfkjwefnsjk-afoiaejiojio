//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60
#define WEATHER_CHANGE_INTERVAL_MINUTES 30
#define WEATHER_CHANGE_INTERVAL_SECONDS (WEATHER_CHANGE_INTERVAL_MINUTES * SECONDS_IN_MINUTE)
#define WEATHER_CHANGE_INTERVAL_MILLISECONDS (WEATHER_CHANGE_INTERVAL_SECONDS * 1000)
#define WEATHER_DESCRIPTION_LENGTH 50
#define WEATHER_ICON_LENGTH 50

typedef struct {
    char description[WEATHER_DESCRIPTION_LENGTH];
    char icon[WEATHER_ICON_LENGTH];
} WeatherType;

WeatherType weatherTypes[WEATHER_TYPES] = {
    { "Sunny", "☀️" },
    { "Cloudy", "☁️" },
    { "Rainy", "☔️" },
    { "Thunderstorm", "⛈️" },
    { "Snowy", "❄️" }
};

int main() {
    srand(time(NULL));
    int currentWeatherType = rand() % WEATHER_TYPES;
    char currentWeatherDescription[WEATHER_DESCRIPTION_LENGTH] = "";
    char currentWeatherIcon[WEATHER_ICON_LENGTH] = "";

    strcpy(currentWeatherDescription, weatherTypes[currentWeatherType].description);
    strcpy(currentWeatherIcon, weatherTypes[currentWeatherType].icon);

    int days = 0;
    while (1) {
        system("clear");
        printf("Weather Forecast for the Next %d Days:\n", DAYS_IN_WEEK);
        for (int i = 0; i < DAYS_IN_WEEK; i++) {
            printf("%s (%s)\n", currentWeatherDescription, currentWeatherIcon);
            currentWeatherType = (currentWeatherType + 1) % WEATHER_TYPES;
            strcpy(currentWeatherDescription, weatherTypes[currentWeatherType].description);
            strcpy(currentWeatherIcon, weatherTypes[currentWeatherType].icon);
            days++;
        }
        usleep(WEATHER_CHANGE_INTERVAL_MILLISECONDS);
    }

    return 0;
}