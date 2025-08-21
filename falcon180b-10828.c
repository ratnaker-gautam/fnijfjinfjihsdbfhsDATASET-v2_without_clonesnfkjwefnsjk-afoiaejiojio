//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER_TYPES 10
#define MAX_TEMPERATURES 50

typedef struct {
    char name[50];
    int temperature;
    int humidity;
} WeatherType;

WeatherType weatherTypes[MAX_WEATHER_TYPES];
int numWeatherTypes = 0;

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        weatherTypes[i].name[0] = '\0';
        weatherTypes[i].temperature = rand() % MAX_TEMPERATURES;
        weatherTypes[i].humidity = rand() % 101;
        numWeatherTypes++;
    }

    int choice;
    do {
        printf("Weather Simulation\n");
        printf("1. Current weather\n");
        printf("2. Forecast for the next 7 days\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                currentWeather();
                break;
            case 2:
                forecast();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}

void currentWeather() {
    int weatherTypeIndex = rand() % numWeatherTypes;
    printf("Current weather: %s\n", weatherTypes[weatherTypeIndex].name);
    printf("Temperature: %d degrees Celsius\n", weatherTypes[weatherTypeIndex].temperature);
    printf("Humidity: %d%%\n", weatherTypes[weatherTypeIndex].humidity);
}

void forecast() {
    int i;
    for (i = 0; i < 7; i++) {
        int weatherTypeIndex = rand() % numWeatherTypes;
        printf("Day %d forecast: %s\n", i+1, weatherTypes[weatherTypeIndex].name);
        printf("Temperature: %d degrees Celsius\n", weatherTypes[weatherTypeIndex].temperature);
        printf("Humidity: %d%%\n", weatherTypes[weatherTypeIndex].humidity);
    }
}