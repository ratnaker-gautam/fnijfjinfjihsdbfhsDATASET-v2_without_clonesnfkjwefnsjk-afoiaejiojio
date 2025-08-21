//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 30

typedef struct {
    int day;
    int temperature; // in Celsius
    int humidity; // in percentage
    int wind_speed; // in km/h
} WeatherDay;

WeatherDay weather_data[NUM_DAYS];

void generate_weather_data() {
    srand(time(NULL));
    for (int i = 0; i < NUM_DAYS; ++i) {
        weather_data[i].day = i + 1;
        weather_data[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        weather_data[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
        weather_data[i].wind_speed = rand() % (MAX_WIND_SPEED + 1);
    }
}

void display_weather_data() {
    printf("Weather Forecast for the next %d days:\n", NUM_DAYS);
    printf("---------------------------------------------------\n");
    printf("| Day | Temperature (°C) | Humidity (%) | Wind Speed (km/h) |\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < NUM_DAYS; ++i) {
        printf("| %3d | %16d | %13d | %16d |\n", 
                weather_data[i].day, 
                weather_data[i].temperature, 
                weather_data[i].humidity, 
                weather_data[i].wind_speed);
    }
    printf("---------------------------------------------------\n");
}

void analyze_weather_data() {
    int avg_temp = 0, avg_humidity = 0, avg_wind_speed = 0;
    
    for (int i = 0; i < NUM_DAYS; ++i) {
        avg_temp += weather_data[i].temperature;
        avg_humidity += weather_data[i].humidity;
        avg_wind_speed += weather_data[i].wind_speed;
    }
    
    avg_temp /= NUM_DAYS;
    avg_humidity /= NUM_DAYS;
    avg_wind_speed /= NUM_DAYS;

    printf("Average Weather Conditions over the next %d days:\n", NUM_DAYS);
    printf("---------------------------------------------------\n");
    printf("Average Temperature: %d °C\n", avg_temp);
    printf("Average Humidity: %d %%\n", avg_humidity);
    printf("Average Wind Speed: %d km/h\n", avg_wind_speed);
    printf("---------------------------------------------------\n");
}

void generate_forecast_report() {
    FILE *file = fopen("weather_forecast.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    fprintf(file, "Weather Forecast Report\n");
    fprintf(file, "---------------------------------------------------\n");
    fprintf(file, "| Day | Temperature (°C) | Humidity (%) | Wind Speed (km/h) |\n");
    fprintf(file, "---------------------------------------------------\n");
    
    for (int i = 0; i < NUM_DAYS; ++i) {
        fprintf(file, "| %3d | %16d | %13d | %16d |\n", 
                weather_data[i].day, 
                weather_data[i].temperature, 
                weather_data[i].humidity, 
                weather_data[i].wind_speed);
    }
    fprintf(file, "---------------------------------------------------\n");
    fclose(file);
    
    printf("Weather forecast report generated: weather_forecast.txt\n");
}

int main() {
    generate_weather_data();
    display_weather_data();
    analyze_weather_data();
    generate_forecast_report();

    return 0;
}