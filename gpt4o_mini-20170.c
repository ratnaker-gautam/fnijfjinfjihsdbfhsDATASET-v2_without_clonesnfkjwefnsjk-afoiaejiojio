//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    float temperature; // in Celsius
    float humidity;    // in percent
    char weather_condition[20];
} WeatherData;

void generate_weather(WeatherData *data, int days);
void print_weather(const WeatherData *data, int days);
void simulate_rain(WeatherData *data);
void simulate_snow(WeatherData *data);

int main() {
    WeatherData weather[MAX_DAYS];
    
    srand(time(NULL));
    generate_weather(weather, MAX_DAYS);
    
    print_weather(weather, MAX_DAYS);
    
    return 0;
}

void generate_weather(WeatherData *data, int days) {
    for (int i = 0; i < days; i++) {
        data[i].day = i + 1;
        data[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        data[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

        // Determine weather condition based on temperature and humidity
        if (data[i].temperature > 30 && data[i].humidity < 30) {
            strcpy(data[i].weather_condition, "Sunny");
        } else if (data[i].temperature > 25 && data[i].humidity >= 30 && data[i].humidity < 60) {
            strcpy(data[i].weather_condition, "Partly Cloudy");
        } else if (data[i].temperature <= 25 && data[i].temperature > 15 && data[i].humidity >= 60) {
            strcpy(data[i].weather_condition, "Cloudy");
        } else if (data[i].temperature <= 15 && data[i].humidity < 100) {
            strcpy(data[i].weather_condition, "Rainy");
            simulate_rain(&data[i]);
        } else if (data[i].humidity == 100 && data[i].temperature <= 0) {
            strcpy(data[i].weather_condition, "Snowy");
            simulate_snow(&data[i]);
        } else {
            strcpy(data[i].weather_condition, "Unknown");
        }
    }
}

void print_weather(const WeatherData *data, int days) {
    printf("\nWeather Forecast for the Next %d Days:\n", days);
    printf("Day\tTemperature (°C)\tHumidity (%)\tCondition\n");
    printf("--------------------------------------------------------\n");
    
    for (int i = 0; i < days; i++) {
        printf("%d\t%.1f\t\t\t%.1f\t\t%s\n", 
               data[i].day, 
               data[i].temperature, 
               data[i].humidity, 
               data[i].weather_condition);
    }
}

void simulate_rain(WeatherData *data) {
    printf("Simulating rain on Day %d with Temperature %.1f°C and Humidity %.1f%%\n", 
           data->day, data->temperature, data->humidity);
    // Additional rain simulation logic can be added here
    sleep(1); // Simulate time delay for rain effect
}

void simulate_snow(WeatherData *data) {
    printf("Simulating snow on Day %d with Temperature %.1f°C and Humidity %.1f%%\n", 
           data->day, data->temperature, data->humidity);
    // Additional snow simulation logic can be added here
    sleep(1); // Simulate time delay for snow effect
}