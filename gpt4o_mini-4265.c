//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -20
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define DAYS 7

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    FOGGY
} WeatherType;

const char *weatherNames[] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Snowy",
    "Foggy"
};

typedef struct {
    int temperature; // in degrees Celsius
    int humidity;    // in percentage
    WeatherType type;
} DailyWeather;

void generateWeather(DailyWeather *today) {
    // Random temperature and humidity
    today->temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    today->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

    // Randomly choose weather type
    today->type = rand() % 5; // 0 to 4 for 5 types of weather
}

void printWeather(DailyWeather weather, const char *day) {
    printf("Weather for %s: \n", day);
    printf("Temperature: %d°C\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Conditions: %s\n", weatherNames[weather.type]);
    printf("-----------------------------\n");
}

void simulateWeekWeather() {
    DailyWeather weekWeather[DAYS];
    const char *daysOfWeek[] = {
        "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    for (int i = 0; i < DAYS; i++) {
        generateWeather(&weekWeather[i]);
        printWeather(weekWeather[i], daysOfWeek[i]);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Imaginative Weekly Weather Simulator!\n");
    printf("Fetching weather data for the coming week...\n");
    printf("-----------------------------\n");

    simulateWeekWeather();

    printf("Enjoy your week and plan accordingly!\n");
    return 0;
}