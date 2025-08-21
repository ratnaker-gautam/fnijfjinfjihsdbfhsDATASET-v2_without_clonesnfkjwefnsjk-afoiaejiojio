//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    int temperature; // Temperature in Celsius
    int humidity;    // Humidity in percentage
} Weather;

void simulateWeather(Weather weather[DAYS]);
void printWeather(const Weather weather[DAYS]);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate weather for the next DAYS
    Weather weather[DAYS];
    simulateWeather(weather);

    // Print out the simulated weather
    printWeather(weather);

    return 0;
}

void simulateWeather(Weather weather[DAYS]) {
    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        weather[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
    }
}

void printWeather(const Weather weather[DAYS]) {
    printf("Weather Simulation for the Next %d Days:\n", DAYS);
    printf("------------------------------------------------\n");
    printf("%-5s %-12s %-10s\n", "Day", "Temperature", "Humidity");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < DAYS; i++) {
        printf("%-5d %-12d %-10d\n", weather[i].day, weather[i].temperature, weather[i].humidity);
    }
    
    printf("------------------------------------------------\n");
}

void printWeatherSummary(const Weather weather[DAYS]) {
    int numSunnyDays = 0;
    int numRainyDays = 0;
    for (int i = 0; i < DAYS; i++) {
        if (weather[i].humidity < 40) {
            numSunnyDays++;
        } else {
            numRainyDays++;
        }
    }
    printf("Weather Summary:\n");
    printf("Number of Sunny Days: %d\n", numSunnyDays);
    printf("Number of Rainy Days: %d\n", numRainyDays);
}

void suggestActivityByWeather(const Weather weather[DAYS]) {
    printf("Suggested Activities for the Next %d Days:\n", DAYS);
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d: ", weather[i].day);
        if (weather[i].humidity < 40) {
            if (weather[i].temperature > 30) {
                printf("Perfect for a beach day!\n");
            } else {
                printf("Great for a picnic in the park!\n");
            }
        } else if (weather[i].humidity >= 40 && weather[i].humidity <= 70) {
            printf("Ideal for a walk or light exercise!\n");
        } else {
            printf("Stay indoors, it's too humid!\n");
        }
    }
}

void analyzeTemperatureVariation(const Weather weather[DAYS]) {
    int maxTemp = weather[0].temperature;
    int minTemp = weather[0].temperature;
    for (int i = 1; i < DAYS; i++) {
        if (weather[i].temperature > maxTemp) {
            maxTemp = weather[i].temperature;
        }
        if (weather[i].temperature < minTemp) {
            minTemp = weather[i].temperature;
        }
    }
    printf("Temperature Analysis:\n");
    printf("Max Temperature: %d°C\n", maxTemp);
    printf("Min Temperature: %d°C\n", minTemp);
}

void detailedWeatherReport(const Weather weather[DAYS]) {
    printf("Detailed Weather Report:\n");
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d - Temperature: %d°C, Humidity: %d%%\n", weather[i].day, weather[i].temperature, weather[i].humidity);
    }
}