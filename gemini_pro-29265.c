//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
} weather_condition_t;

// Define the temperature range
#define MIN_TEMPERATURE -20
#define MAX_TEMPERATURE 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the time interval (in minutes)
#define TIME_INTERVAL 15

// Create a struct to store the weather data
typedef struct {
    weather_condition_t condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_data_t;

// Create a function to generate a random weather condition
weather_condition_t generate_weather_condition() {
    int random_number = rand() % 4;

    switch (random_number) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINING;
        case 3:
            return SNOWING;
        default:
            return SUNNY;
    }
}

// Create a function to generate a random temperature
int generate_temperature() {
    return MIN_TEMPERATURE + (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1));
}

// Create a function to generate a random humidity
int generate_humidity() {
    return MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));
}

// Create a function to generate a random wind speed
int generate_wind_speed() {
    return MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));
}

// Create a function to print the weather data
void print_weather_data(weather_data_t weather_data) {
    printf("Weather condition: ");

    switch (weather_data.condition) {
        case SUNNY:
            printf("SUNNY");
            break;
        case CLOUDY:
            printf("CLOUDY");
            break;
        case RAINING:
            printf("RAINING");
            break;
        case SNOWING:
            printf("SNOWING");
            break;
        default:
            printf("SUNNY");
            break;
    }

    printf("\nTemperature: %d degrees Celsius\n", weather_data.temperature);
    printf("Humidity: %d percent\n", weather_data.humidity);
    printf("Wind speed: %d kilometers per hour\n", weather_data.wind_speed);
}

// Create a function to simulate the weather
void simulate_weather() {
    // Initialize the weather data
    weather_data_t weather_data;

    // Generate the initial weather conditions
    weather_data.condition = generate_weather_condition();
    weather_data.temperature = generate_temperature();
    weather_data.humidity = generate_humidity();
    weather_data.wind_speed = generate_wind_speed();

    // Print the initial weather data
    print_weather_data(weather_data);

    // Simulate the weather for a period of time
    for (int i = 0; i < (24 * 60 / TIME_INTERVAL); i++) {
        // Update the weather data
        weather_data.condition = generate_weather_condition();
        weather_data.temperature = generate_temperature();
        weather_data.humidity = generate_humidity();
        weather_data.wind_speed = generate_wind_speed();

        // Print the updated weather data
        print_weather_data(weather_data);

        // Wait for the next time interval
        sleep(TIME_INTERVAL * 60);
    }
}

// Main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Simulate the weather
    simulate_weather();

    return 0;
}