//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_DAYS 30
#define MAX_TEMP 35
#define MIN_TEMP -5
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 20

typedef struct {
    int day;
    char weather_condition[20];
    float temperature;
    float humidity;
} WeatherDay;

const char* weather_conditions[] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Stormy",
    "Snowy"
};

// Function to generate random temperature
float generate_temperature() {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Function to generate random humidity
float generate_humidity() {
    return (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
}

// Function to generate random weather condition
const char* generate_weather_condition() {
    int index = rand() % (sizeof(weather_conditions) / sizeof(weather_conditions[0]));
    return weather_conditions[index];
}

// Function to create and simulate weather for the month
void generate_weather_forecast(WeatherDay forecast[]) {
    for (int i = 0; i < NUM_DAYS; i++) {
        forecast[i].day = i + 1; 
        forecast[i].temperature = generate_temperature();
        forecast[i].humidity = generate_humidity();
        strcpy(forecast[i].weather_condition, generate_weather_condition());
    }
}

// Function to print the weather forecast
void print_weather_forecast(const WeatherDay forecast[]) {
    printf("    Weather Forecast for the Month\n");
    printf("----------------------------------------------------\n");
    printf("Day\tCondition\tTemperature (°C)\tHumidity (%%)\n");
    printf("----------------------------------------------------\n");
    
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%2d\t%-15s\t%6.2f\t\t%6.2f\n", 
               forecast[i].day, 
               forecast[i].weather_condition, 
               forecast[i].temperature, 
               forecast[i].humidity);
    }
    printf("----------------------------------------------------\n");
}

// Function to find the average temperature and humidity
void calculate_averages(const WeatherDay forecast[], float* avg_temp, float* avg_humidity) {
    float total_temp = 0;
    float total_humidity = 0;

    for (int i = 0; i < NUM_DAYS; i++) {
        total_temp += forecast[i].temperature;
        total_humidity += forecast[i].humidity;
    }
    
    *avg_temp = total_temp / NUM_DAYS;
    *avg_humidity = total_humidity / NUM_DAYS;
}

// Main function
int main() {
    srand(time(NULL));  // Seed for random number generation
    
    WeatherDay forecast[NUM_DAYS];  // Array to hold the weather forecast
    
    // Generate the weather forecast
    generate_weather_forecast(forecast);
    
    // Print the weather forecast
    print_weather_forecast(forecast);
    
    // Calculate and display the overall averages
    float avg_temp, avg_humidity;
    calculate_averages(forecast, &avg_temp, &avg_humidity);
    
    printf("Average Temperature: %.2f °C\n", avg_temp);
    printf("Average Humidity: %.2f %%\n", avg_humidity);
    
    return 0;
}