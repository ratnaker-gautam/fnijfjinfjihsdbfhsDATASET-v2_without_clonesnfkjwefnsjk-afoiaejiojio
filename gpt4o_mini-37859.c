//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    int temperature; // in Celsius
    int humidity;    // in percentage
    char weather_condition[20]; // Clear, Rainy, Cloudy, etc.
} WeatherReport;

char* generate_weather_condition() {
    int rand_condition = rand() % 4;
    switch (rand_condition) {
        case 0: return "Sunny";
        case 1: return "Rainy";
        case 2: return "Cloudy";
        case 3: return "Stormy";
        default: return "Unknown";
    }
}

void generate_weather_reports(WeatherReport reports[], int days) {
    for (int i = 0; i < days; i++) {
        reports[i].day = i + 1;
        reports[i].temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
        reports[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
        snprintf(reports[i].weather_condition, sizeof(reports[i].weather_condition), "%s", generate_weather_condition());
    }
}

void display_weather_reports(WeatherReport reports[], int days) {
    printf("Weather Forecast for the Month:\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\tCondition\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < days; i++) {
        printf("%d\t%d\t\t\t%d\t\t%s\n", reports[i].day, reports[i].temperature, reports[i].humidity, reports[i].weather_condition);
    }
}

void find_extreme_weather(WeatherReport reports[], int days) {
    int max_temp = MIN_TEMPERATURE, min_temp = MAX_TEMPERATURE;
    int max_humidity = MIN_HUMIDITY, min_humidity = MAX_HUMIDITY;
    
    for (int i = 0; i < days; i++) {
        if (reports[i].temperature > max_temp) {
            max_temp = reports[i].temperature;
        }
        if (reports[i].temperature < min_temp) {
            min_temp = reports[i].temperature;
        }
        if (reports[i].humidity > max_humidity) {
            max_humidity = reports[i].humidity;
        }
        if (reports[i].humidity < min_humidity) {
            min_humidity = reports[i].humidity;
        }
    }

    printf("\nExtreme Weather Conditions:\n");
    printf("Maximum Temperature: %d°C\n", max_temp);
    printf("Minimum Temperature: %d°C\n", min_temp);
    printf("Maximum Humidity: %d%%\n", max_humidity);
    printf("Minimum Humidity: %d%%\n", min_humidity);
}

int main() {
    srand(time(NULL));
    
    WeatherReport reports[MAX_DAYS];
    int days = MAX_DAYS;

    generate_weather_reports(reports, days);
    display_weather_reports(reports, days);
    find_extreme_weather(reports, days);

    return 0;
}