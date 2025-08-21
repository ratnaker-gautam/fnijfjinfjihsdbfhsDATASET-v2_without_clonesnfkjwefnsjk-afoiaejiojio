//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMPERATURE 40    // Maximum temperature
#define MIN_TEMPERATURE -10   // Minimum temperature
#define MAX_HUMIDITY 100      // Maximum humidity
#define MIN_HUMIDITY 0        // Minimum humidity
#define MAX_WIND_SPEED 25     // Maximum wind speed
#define MIN_WIND_SPEED 0      // Minimum wind speed

typedef struct Weather {
    float temperature;        // in degrees Celsius
    float humidity;           // in percentage
    float wind_speed;         // in km/h
} Weather;

Weather generate_random_weather() {
    Weather current_weather;
    
    // Generate random temperature
    current_weather.temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;

    // Generate random humidity
    current_weather.humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

    // Generate random wind speed
    current_weather.wind_speed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;

    return current_weather;
}

void display_weather(Weather weather) {
    printf("Current Weather:\n");
    printf("Temperature: %.2f °C\n", weather.temperature);
    printf("Humidity: %.2f %%\n", weather.humidity);
    printf("Wind Speed: %.2f km/h\n", weather.wind_speed);
    printf("-------------------------------\n");
}

void simulate_weather(int duration) {
    time_t start_time = time(NULL);
    
    while (difftime(time(NULL), start_time) < duration) {
        Weather current_weather = generate_random_weather();
        display_weather(current_weather);
        sleep(5); // Pause for 5 seconds before generating new weather
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    int duration = 30; // Duration of the simulation in seconds
    printf("Starting Weather Simulation for %d seconds...\n", duration);
    printf("-------------------------------\n");
    
    simulate_weather(duration);
    
    printf("Weather Simulation Finished.\n");
    return 0;
}