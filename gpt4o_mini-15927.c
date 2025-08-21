//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CITIES 5
#define MAX_WEATHER_TYPES 6

typedef struct {
    char name[50];
    char weatherType[50];
    float temperature;
    float humidity;
} City;

const char *weatherTypes[MAX_WEATHER_TYPES] = {
    "Neon Rain",
    "Acid Fog",
    "Radiant Sun",
    "Cyber Snow",
    "Electric Storm",
    "Holo Overcast"
};

void generateWeatherData(City *cities, int count) {
    for (int i = 0; i < count; i++) {
        strcpy(cities[i].name, "City ");
        int cityIndex = i + 1;
        sprintf(cities[i].name + strlen(cities[i].name), "%d", cityIndex);
        
        int weatherIndex = rand() % MAX_WEATHER_TYPES;
        strcpy(cities[i].weatherType, weatherTypes[weatherIndex]);
        
        cities[i].temperature = (rand() % 101) - 50; // Random temperature between -50 and +50
        cities[i].humidity = (rand() % 101); // Random humidity between 0% and 100%
    }
}

void displayWeather(const City *cities, int count) {
    printf("\n+++++++ CYBER WEATHER SIMULATION +++++++\n");
    printf("| %-10s | %-15s | %-12s | %-8s |\n", "CITY", "WEATHER TYPE", "TEMP (°C)", "HUMIDITY (%)");
    printf("+-------------+-----------------+--------------+----------+\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-10s | %-15s | %-12.2f | %-8.2f |\n", 
            cities[i].name, 
            cities[i].weatherType, 
            cities[i].temperature, 
            cities[i].humidity);
    }
    
    printf("+-------------+-----------------+--------------+----------+\n");
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    
    generateWeatherData(cities, MAX_CITIES);
    displayWeather(cities, MAX_CITIES);

    while (1) {
        printf("\nIn the Neon City, the weather is always changing. Press 'R' to refresh, or 'Q' to quit: ");
        char choice;
        scanf(" %c", &choice);

        if (choice == 'R' || choice == 'r') {
            generateWeatherData(cities, MAX_CITIES);
            displayWeather(cities, MAX_CITIES);
        } else if (choice == 'Q' || choice == 'q') {
            printf("Leaving the illuminated cityscape...\n");
            break;
        } else {
            printf("Invalid option. Try again, Chummer.\n");
        }
    }

    return 0;
}