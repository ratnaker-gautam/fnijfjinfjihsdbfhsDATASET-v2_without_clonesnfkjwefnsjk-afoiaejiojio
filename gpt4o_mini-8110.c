//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUMBER_OF_CITIES 5
#define DAYS_IN_FORECAST 7

// Structure to represent a city
typedef struct {
    char name[50];
    float temperature[DAYS_IN_FORECAST]; // in Celsius
    float humidity[DAYS_IN_FORECAST]; // in percentage
    char weather_description[DAYS_IN_FORECAST][50]; // description of weather condition
} City;

// Function to generate random temperatures
float generate_temperature() {
    return (float)(rand() % 351 - 100) / 10; // Random temp from -10.0 to 35.0
}

// Function to generate random humidity
float generate_humidity() {
    return (float)(rand() % 101); // Random humidity from 0 to 100
}

// Function to pick a random weather description
void generate_weather_description(char *description) {
    const char *descriptions[] = {
        "Sunny", "Cloudy", "Rainy", "Snowy", "Windy", "Stormy", "Foggy"
    };
    int rand_index = rand() % 7;
    sprintf(description, "%s", descriptions[rand_index]);
}

// Function to initialize weather data for cities
void initialize_weather_data(City *cities) {
    const char *city_names[NUMBER_OF_CITIES] = {
        "New York", "London", "Tokyo", "Sydney", "Cairo"
    };
    for (int i = 0; i < NUMBER_OF_CITIES; i++) {
        snprintf(cities[i].name, sizeof(cities[i].name), "%s", city_names[i]);
        for (int j = 0; j < DAYS_IN_FORECAST; j++) {
            cities[i].temperature[j] = generate_temperature();
            cities[i].humidity[j] = generate_humidity();
            generate_weather_description(cities[i].weather_description[j]);
        }
    }
}

// Function to print weather report
void print_weather_report(City *cities) {
    printf("%-15s %-10s %-10s %-20s\n", "City", "Temp (°C)", "Humidity (%)", "Weather Description");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < NUMBER_OF_CITIES; i++) {
        for (int j = 0; j < DAYS_IN_FORECAST; j++) {
            printf("%-15s %-10.1f %-10.1f %-20s\n", cities[i].name,
                cities[i].temperature[j], cities[i].humidity[j], cities[i].weather_description[j]);
        }
        printf("-------------------------------------------------------------\n");
    }
}

// Function to save weather report to a file
void save_weather_report_to_file(City *cities, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(file, "%-15s %-10s %-10s %-20s\n", "City", "Temp (°C)", "Humidity (%)", "Weather Description");
    fprintf(file, "-------------------------------------------------------------\n");
    for (int i = 0; i < NUMBER_OF_CITIES; i++) {
        for (int j = 0; j < DAYS_IN_FORECAST; j++) {
            fprintf(file, "%-15s %-10.1f %-10.1f %-20s\n", cities[i].name,
                cities[i].temperature[j], cities[i].humidity[j], cities[i].weather_description[j]);
        }
        fprintf(file, "-------------------------------------------------------------\n");
    }
    fclose(file);
    printf("Weather report saved to %s\n", filename);
}

int main() {
    srand((unsigned int)time(NULL)); // Seed for random number generation

    City cities[NUMBER_OF_CITIES];

    initialize_weather_data(cities);
    print_weather_report(cities);
    
    save_weather_report_to_file(cities, "weather_report.txt");

    return 0;
}