//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30

typedef struct {
    float temperature; // in Celsius
    float humidity;    // in percentage
    float wind_speed;  // in km/h
} WeatherData;

WeatherData generate_weather_data() {
    WeatherData data;
    data.temperature = (rand() % 401 - 200) / 10.0; // Between -20.0 and 20.0
    data.humidity = rand() % 101; // Between 0 and 100
    data.wind_speed = rand() % 151; // Up to 150 km/h
    return data;
}

void print_weather_report(WeatherData *data, int day) {
    printf("Day %2d: Temperature: %.1f°C, Humidity: %.1f%%, Wind Speed: %.1f km/h\n",
           day + 1, data[day].temperature, data[day].humidity, data[day].wind_speed);
}

float calculate_average_temperature(WeatherData *data) {
    float total_temp = 0.0f;
    for (int i = 0; i < NUM_DAYS; i++) {
        total_temp += data[i].temperature;
    }
    return total_temp / NUM_DAYS;
}

float calculate_average_humidity(WeatherData *data) {
    float total_hum = 0.0f;
    for (int i = 0; i < NUM_DAYS; i++) {
        total_hum += data[i].humidity;
    }
    return total_hum / NUM_DAYS;
}

float calculate_average_wind_speed(WeatherData *data) {
    float total_wind = 0.0f;
    for (int i = 0; i < NUM_DAYS; i++) {
        total_wind += data[i].wind_speed;
    }
    return total_wind / NUM_DAYS;
}

void display_summary(WeatherData *data) {
    printf("\nWeather Summary over %d Days:\n", NUM_DAYS);
    printf("Average Temperature: %.1f°C\n", calculate_average_temperature(data));
    printf("Average Humidity: %.1f%%\n", calculate_average_humidity(data));
    printf("Average Wind Speed: %.1f km/h\n", calculate_average_wind_speed(data));
}

int main() {
    srand(time(0));
    WeatherData weather_data[NUM_DAYS];
    
    // Generating weather data for 30 days
    for (int i = 0; i < NUM_DAYS; i++) {
        weather_data[i] = generate_weather_data();
    }

    // Printing daily reports
    printf("Daily Weather Reports:\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        print_weather_report(weather_data, i);
    }

    // Displaying summary of the weather data
    display_summary(weather_data);
    
    return 0;
}