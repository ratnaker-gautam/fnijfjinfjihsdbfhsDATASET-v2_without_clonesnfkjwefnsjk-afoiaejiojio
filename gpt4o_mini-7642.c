//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define MAX_TEMP 40
#define MIN_TEMP -10

typedef struct {
    int day;
    char weather[20];  // sunny, rainy, cloudy, stormy
    int temperature;
} WeatherReport;

void generateWeatherReport(WeatherReport *report) {
    const char *weathers[] = {"Sunny", "Rainy", "Cloudy", "Stormy"};

    report->day = rand() % DAYS + 1; // days from 1 to 7
    int weatherIndex = rand() % 4; // random weather condition
    strcpy(report->weather, weathers[weatherIndex]);
    report->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP; // temperature from MIN_TEMP to MAX_TEMP
}

void printReport(WeatherReport report) {
    printf("Day %d: Weather is %s with a temperature of %d°C.\n", 
            report.day, report.weather, report.temperature);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    WeatherReport reports[DAYS];

    // Generate the weekly weather report
    for (int i = 0; i < DAYS; i++) {
        generateWeatherReport(&reports[i]);
    }

    // Print the weekly weather report
    printf("Weekly Weather Report:\n");
    for (int i = 0; i < DAYS; i++) {
        printReport(reports[i]);
    }

    // Calculate average temperature for the week
    int totalTemperature = 0;
    for (int i = 0; i < DAYS; i++) {
        totalTemperature += reports[i].temperature;
    }
    float averageTemperature = totalTemperature / (float)DAYS;
    printf("Average Temperature for the week: %.2f°C\n", averageTemperature);
    
    // Count the occurrences of each weather type
    int sunnyDays = 0, rainyDays = 0, cloudyDays = 0, stormyDays = 0;
    for (int i = 0; i < DAYS; i++) {
        if (strcmp(reports[i].weather, "Sunny") == 0) sunnyDays++;
        else if (strcmp(reports[i].weather, "Rainy") == 0) rainyDays++;
        else if (strcmp(reports[i].weather, "Cloudy") == 0) cloudyDays++;
        else if (strcmp(reports[i].weather, "Stormy") == 0) stormyDays++;
    }

    // Print the weather occurrences
    printf("\nWeather Occurrences in the week:\n");
    printf("Sunny Days: %d\n", sunnyDays);
    printf("Rainy Days: %d\n", rainyDays);
    printf("Cloudy Days: %d\n", cloudyDays);
    printf("Stormy Days: %d\n", stormyDays);
    
    // Predict the next day's weather based on average temperature
    printf("\nPredicted Weather for next day:\n");
    if (averageTemperature > 25) {
        printf("It's likely to be Sunny with a high of around %d°C.\n", MAX_TEMP);
    } else if (averageTemperature >= 15) {
        printf("Expect mostly Cloudy weather with chances of Rain.\n");
    } else {
        printf("Prepare for colder days, potential Stormy weather ahead!\n");
    }

    return 0;
}