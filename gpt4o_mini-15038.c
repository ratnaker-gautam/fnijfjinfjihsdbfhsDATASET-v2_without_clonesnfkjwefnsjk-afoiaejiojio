//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CITY_NAME_LENGTH 50
#define MAX_NUM_CITIES 10
#define SIMULATION_DAYS 7

typedef struct {
    char name[MAX_CITY_NAME_LENGTH];
    float temperature; // in Celsius
    float humidity;    // in percentage
    float wind_speed;  // in m/s
} WeatherData;

void generate_random_weather(WeatherData *data) {
    data->temperature = (rand() % 351 - 100) / 10.0; // from -10.0 to 35.0 degrees Celsius
    data->humidity = rand() % 101;                    // from 0 to 100 percent
    data->wind_speed = (rand() % 181) / 10.0;         // from 0.0 to 18.0 m/s
}

void display_weather(const WeatherData *data, int days) {
    printf("Weather Simulation for %s\n", data->name);
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWind Speed (m/s)\n");
    for (int i = 0; i < days; i++) {
        printf("%d\t%.1f\t\t\t%.1f\t\t%.1f\n", i + 1, data[i].temperature, data[i].humidity, data[i].wind_speed);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    
    WeatherData cities[MAX_NUM_CITIES];
    int num_cities = 0;

    printf("Welcome to the Weather Simulation Program!\n");

    while (num_cities < MAX_NUM_CITIES) {
        printf("Enter the name of city %d (or type 'exit' to finish): ", num_cities + 1);
        char city_name[MAX_CITY_NAME_LENGTH];
        fgets(city_name, sizeof(city_name), stdin);
        city_name[strcspn(city_name, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(city_name, "exit") == 0) {
            break;
        }

        strncpy(cities[num_cities].name, city_name, MAX_CITY_NAME_LENGTH - 1);
        cities[num_cities].name[MAX_CITY_NAME_LENGTH - 1] = '\0'; // Ensure null termination

        for (int j = 0; j < SIMULATION_DAYS; j++) {
            generate_random_weather(&cities[num_cities]);
        }
        
        num_cities++;
    }

    printf("\nSimulating weather data...\n\n");

    for (int i = 0; i < num_cities; i++) {
        WeatherData daily_weather[SIMULATION_DAYS];
        for (int j = 0; j < SIMULATION_DAYS; j++) {
            generate_random_weather(&daily_weather[j]);
        }
        
        display_weather(daily_weather, SIMULATION_DAYS);
    }

    printf("Thank you for using the Weather Simulation Program! Goodbye.\n");

    return 0;
}