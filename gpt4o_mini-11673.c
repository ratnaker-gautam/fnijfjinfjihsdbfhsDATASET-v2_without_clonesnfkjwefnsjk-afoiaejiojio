//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_WEATHER_TYPES 5

typedef struct {
    char name[50];
    float temperature;
    float humidity; 
    char weather_type[20];
} CityWeather;

const char* weather_types[MAX_WEATHER_TYPES] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Stormy",
    "Snowy"
};

void generate_weather(CityWeather *city) {
    city->temperature = (rand() % 51) - 10.0; // Temperature range -10 to 40
    city->humidity = (rand() % 101); // Humidity percentage
    int weather_index = rand() % MAX_WEATHER_TYPES;
    snprintf(city->weather_type, sizeof(city->weather_type), "%s", weather_types[weather_index]);
}

void print_weather_report(CityWeather *cities, int count) {
    printf("\n*** Weather Report ***\n");
    for (int i = 0; i < count; i++) {
        printf("City: %s\n", cities[i].name);
        printf("Temperature: %.2f°C\n", cities[i].temperature);
        printf("Humidity: %.2f%%\n", cities[i].humidity);
        printf("Weather Type: %s\n", cities[i].weather_type);
        printf("----------------------\n");
    }
}

int main() {
    srand(time(NULL));
    
    CityWeather cities[MAX_CITIES] = {
        {"New York", 0.0, 0.0, ""},
        {"Los Angeles", 0.0, 0.0, ""},
        {"Chicago", 0.0, 0.0, ""},
        {"Houston", 0.0, 0.0, ""},
        {"Phoenix", 0.0, 0.0, ""},
        {"Philadelphia", 0.0, 0.0, ""},
        {"San Antonio", 0.0, 0.0, ""},
        {"San Diego", 0.0, 0.0, ""},
        {"Dallas", 0.0, 0.0, ""},
        {"San Jose", 0.0, 0.0, ""}
    };
    
    int city_count = sizeof(cities) / sizeof(cities[0]);

    for (int i = 0; i < city_count; i++) {
        generate_weather(&cities[i]);
    }

    print_weather_report(cities, city_count);

    char command;
    while (1) {
        printf("\nWould you like to regenerate the weather for all cities? (y/n): ");
        scanf(" %c", &command);
        if (command == 'y' || command == 'Y') {
            for (int i = 0; i < city_count; i++) {
                generate_weather(&cities[i]);
            }
            print_weather_report(cities, city_count);
        } else if (command == 'n' || command == 'N') {
            printf("Exiting the weather simulation. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please enter 'y' or 'n'.\n");
        }
    }

    return 0;
}