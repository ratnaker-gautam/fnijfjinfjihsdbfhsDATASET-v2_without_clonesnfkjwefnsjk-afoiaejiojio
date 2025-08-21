//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DAYS 7
#define CITIES 5

typedef struct {
    char name[20];
    float temp;
    float humidity;
    char condition[10];
} Weather;

void generateWeather(Weather *w) {
    const char *cities[CITIES] = {"CityA", "CityB", "CityC", "CityD", "CityE"};
    const char *conditions[] = {"Sunny", "Cloudy", "Rainy", "Windy", "Stormy"};
    
    strcpy(w->name, cities[rand() % CITIES]);
    w->temp = 15 + (float)(rand() % 151) / 10; // 15.0 to 30.0 degrees
    w->humidity = rand() % 101; // 0 to 100 %
    strcpy(w->condition, conditions[rand() % 5]);
}

void displayWeather(Weather *w) {
    printf("Weather for %s:\n", w->name);
    printf("Temperature: %.1f°C\n", w->temp);
    printf("Humidity: %.1f%%\n", w->humidity);
    printf("Condition: %s\n\n", w->condition);
}

void simulateWeekWeather() {
    Weather week[DAYS];
    srand(time(NULL));

    printf("Weekly Weather Forecast:\n");
    for (int day = 0; day < DAYS; day++) {
        printf("Day %d:\n", day + 1);
        generateWeather(&week[day]);
        displayWeather(&week[day]);
    }
}

void saveToFile(Weather *w, const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file) {
        fprintf(file, "%s, %.1f, %.1f, %s\n", w->name, w->temp, w->humidity, w->condition);
        fclose(file);
    } else {
        fprintf(stderr, "Error opening file for writing.\n");
    }
}

void readFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    char buffer[100];
    if (file) {
        printf("Weather Data from File:\n");
        while (fgets(buffer, sizeof(buffer), file)) {
            printf("%s", buffer);
        }
        fclose(file);
    } else {
        fprintf(stderr, "Error opening file for reading.\n");
    }
}

int main() {
    Weather today;
    char filename[] = "weather_data.txt";
    
    // Simulate week's weather and save to file
    for (int i = 0; i < DAYS; i++) {
        generateWeather(&today);
        saveToFile(&today, filename);
    }

    // Display the forecast
    simulateWeekWeather();

    // Read the data back
    readFromFile(filename);

    return 0;
}