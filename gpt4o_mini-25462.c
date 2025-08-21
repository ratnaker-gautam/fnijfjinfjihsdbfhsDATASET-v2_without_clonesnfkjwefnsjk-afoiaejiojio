//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 150
#define MIN_WIND_SPEED 0
#define NUM_FORECASTS 5

typedef struct {
    int temperature; // in degrees Celsius
    int humidity;    // in percentage
    int wind_speed;  // in km/h
} WeatherData;

void generateWeatherData(WeatherData *data) {
    data->temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    data->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    data->wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
}

void printWeatherData(WeatherData *data, int forecast_day) {
    printf("Forecast for Day %d:\n", forecast_day);
    printf("Temperature: %d °C\n", data->temperature);
    printf("Humidity: %d %%\n", data->humidity);
    printf("Wind Speed: %d km/h\n\n", data->wind_speed);
}

void paranoiaCheck(WeatherData *data, int forecast_day) {
    if (data->temperature > 35) {
        printf("WARNING: Day %d is too hot! Take precautions!\n", forecast_day);
    }
    if (data->humidity > 80) {
        printf("ALERT: Day %d might feel too humid! Dress accordingly!\n", forecast_day);
    }
    if (data->wind_speed > 100) {
        printf("CAUTION: Extreme wind speed on Day %d! Stay indoors!\n", forecast_day);
    }
}

void simulateWeather(int days) {
    WeatherData forecasts[NUM_FORECASTS];

    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < days; i++) {
        generateWeatherData(&forecasts[i]);
        printWeatherData(&forecasts[i], i + 1);
        paranoiaCheck(&forecasts[i], i + 1);
        sleep(1); // Pausing to simulate during days (for e.g., a day is 1 second)
    }
}

int main() {
    int simulation_days = NUM_FORECASTS;

    printf("Weather Simulation: Stay alert!\n\n");
    simulateWeather(simulation_days);

    printf("Simulation complete. Remember, stay vigilant in your weather awareness!\n");
    return 0;
}