//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible weather conditions
enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the weather data structure
struct weather_data {
    enum weather condition;
    int temperature;
    int humidity;
    int wind_speed;
};

// Generate a random weather condition
enum weather generate_weather() {
    // Use the time as the seed for the random number generator
    srand(time(NULL));

    // Generate a random number between 0 and 3
    int random_number = rand() % 4;

    // Return the corresponding weather condition
    switch (random_number) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINY;
        case 3:
            return STORMY;
        default:
            return SUNNY; // Default to sunny weather
    }
}

// Generate a random temperature between -20 and 40 degrees Celsius
int generate_temperature() {
    // Use the time as the seed for the random number generator
    srand(time(NULL));

    // Generate a random number between -20 and 40
    int random_number = rand() % 61 - 20;

    // Return the temperature
    return random_number;
}

// Generate a random humidity between 0 and 100 percent
int generate_humidity() {
    // Use the time as the seed for the random number generator
    srand(time(NULL));

    // Generate a random number between 0 and 100
    int random_number = rand() % 101;

    // Return the humidity
    return random_number;
}

// Generate a random wind speed between 0 and 100 kilometers per hour
int generate_wind_speed() {
    // Use the time as the seed for the random number generator
    srand(time(NULL));

    // Generate a random number between 0 and 100
    int random_number = rand() % 101;

    // Return the wind speed
    return random_number;
}

// Print the weather data
void print_weather_data(struct weather_data weather) {
    // Print the weather condition
    switch (weather.condition) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINY:
            printf("The weather is rainy.\n");
            break;
        case STORMY:
            printf("The weather is stormy.\n");
            break;
    }

    // Print the temperature
    printf("The temperature is %d degrees Celsius.\n", weather.temperature);

    // Print the humidity
    printf("The humidity is %d percent.\n", weather.humidity);

    // Print the wind speed
    printf("The wind speed is %d kilometers per hour.\n", weather.wind_speed);
}

// Main function
int main() {
    // Generate a random weather condition
    enum weather condition = generate_weather();

    // Generate a random temperature
    int temperature = generate_temperature();

    // Generate a random humidity
    int humidity = generate_humidity();

    // Generate a random wind speed
    int wind_speed = generate_wind_speed();

    // Create a weather data structure
    struct weather_data weather = {
        .condition = condition,
        .temperature = temperature,
        .humidity = humidity,
        .wind_speed = wind_speed
    };

    // Print the weather data
    print_weather_data(weather);

    return 0;
}