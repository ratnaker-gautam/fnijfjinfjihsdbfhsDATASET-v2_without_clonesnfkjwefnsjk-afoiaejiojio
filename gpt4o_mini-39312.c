//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_MONTH 30
#define MONTHS_IN_YEAR 12

typedef struct {
    int day;
    int month;
    float temperature; // In degrees Celsius
    float humidity;    // In percentage
    float precipitation; // In mm
} WeatherData;

void generateWeatherData(WeatherData *data, int year) {
    srand(time(NULL));

    for (int month = 0; month < MONTHS_IN_YEAR; month++) {
        for (int day = 0; day < DAYS_IN_MONTH; day++) {
            data[month * DAYS_IN_MONTH + day].day = day + 1;
            data[month * DAYS_IN_MONTH + day].month = month + 1;

            // Simulated temperature between -10 and +35 degrees Celsius
            data[month * DAYS_IN_MONTH + day].temperature = (float)(rand() % 460 - 100) / 10.0;
            
            // Simulated humidity between 20% and 100%
            data[month * DAYS_IN_MONTH + day].humidity = (float)(rand() % 811 + 200) / 10.0;

            // Simulated precipitation between 0 and 100 mm
            data[month * DAYS_IN_MONTH + day].precipitation = (float)(rand() % 1000) / 10.0;
        }
    }
}

void printWeatherData(WeatherData *data) {
    printf("Weather Data for the Year:\n");
    for (int month = 0; month < MONTHS_IN_YEAR; month++) {
        printf("Month: %d\n", month + 1);
        printf("Day\tTemperature (°C)\tHumidity (%%)\tPrecipitation (mm)\n");
        for (int day = 0; day < DAYS_IN_MONTH; day++) {
            WeatherData wd = data[month * DAYS_IN_MONTH + day];
            printf("%d\t%.1f\t\t\t%.1f\t\t%.1f\n",
                   wd.day, wd.temperature, wd.humidity, wd.precipitation);
        }
        printf("\n");
    }
}

float calculateAverageTemperature(WeatherData *data) {
    float totalTemp = 0.0;
    for (int i = 0; i < DAYS_IN_MONTH * MONTHS_IN_YEAR; i++) {
        totalTemp += data[i].temperature;
    }
    return totalTemp / (DAYS_IN_MONTH * MONTHS_IN_YEAR);
}

float calculateAverageHumidity(WeatherData *data) {
    float totalHumidity = 0.0;
    for (int i = 0; i < DAYS_IN_MONTH * MONTHS_IN_YEAR; i++) {
        totalHumidity += data[i].humidity;
    }
    return totalHumidity / (DAYS_IN_MONTH * MONTHS_IN_YEAR);
}

float calculateTotalPrecipitation(WeatherData *data) {
    float totalPrecipitation = 0.0;
    for (int i = 0; i < DAYS_IN_MONTH * MONTHS_IN_YEAR; i++) {
        totalPrecipitation += data[i].precipitation;
    }
    return totalPrecipitation;
}

void printStatistics(WeatherData *data) {
    float avgTemp = calculateAverageTemperature(data);
    float avgHumidity = calculateAverageHumidity(data);
    float totalPrecp = calculateTotalPrecipitation(data);

    printf("Weather Statistics:\n");
    printf("Average Temperature: %.2f °C\n", avgTemp);
    printf("Average Humidity: %.2f %%\n", avgHumidity);
    printf("Total Precipitation for the Year: %.2f mm\n", totalPrecp);
}

int main() {
    WeatherData weatherData[DAYS_IN_MONTH * MONTHS_IN_YEAR];
    int year = 2023;

    generateWeatherData(weatherData, year);
    printWeatherData(weatherData);
    printStatistics(weatherData);

    return 0;
}