//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7

typedef struct {
    int day;
    float temperature;
    float humidity;
    float windSpeed;
} WeatherData;

void initializeWeatherData(WeatherData *data, int day);
void generateWeatherData(WeatherData *data);
void printWeatherReport(WeatherData *data);
void printSummary(WeatherData *data);

int main() {
    WeatherData weekWeather[NUM_DAYS];
    
    for (int i = 0; i < NUM_DAYS; i++) {
        initializeWeatherData(&weekWeather[i], i + 1);
        generateWeatherData(&weekWeather[i]);
    }

    printWeatherReport(weekWeather);
    printSummary(weekWeather);
    
    return 0;
}

void initializeWeatherData(WeatherData *data, int day) {
    data->day = day;
    data->temperature = 0.0;
    data->humidity = 0.0;
    data->windSpeed = 0.0;
}

void generateWeatherData(WeatherData *data) {
    data->temperature = ((rand() % 351) / 10.0) + 10.0;  // Random temperature between 10.0 and 35.0
    data->humidity = (rand() % 101);                      // Random humidity between 0 and 100
    data->windSpeed = ((rand() % 101) / 10.0);           // Random wind speed between 0.0 and 10.0
}

void printWeatherReport(WeatherData *data) {
    printf("Weather Report for the Week:\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWind Speed (m/s)\n");
    printf("-----------------------------------------------------\n");
    
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%.1f\t\t\t%.1f\t\t%.1f\n", 
               data[i].day, 
               data[i].temperature, 
               data[i].humidity, 
               data[i].windSpeed);
    }
    printf("-----------------------------------------------------\n");
}

void printSummary(WeatherData *data) {
    float totalTemperature = 0.0;
    float totalHumidity = 0.0;
    float totalWindSpeed = 0.0;

    for (int i = 0; i < NUM_DAYS; i++) {
        totalTemperature += data[i].temperature;
        totalHumidity += data[i].humidity;
        totalWindSpeed += data[i].windSpeed;
    }

    printf("Summary:\n");
    printf("Average Temperature: %.2f °C\n", totalTemperature / NUM_DAYS);
    printf("Average Humidity: %.2f %%\n", totalHumidity / NUM_DAYS);
    printf("Average Wind Speed: %.2f m/s\n", totalWindSpeed / NUM_DAYS);
}