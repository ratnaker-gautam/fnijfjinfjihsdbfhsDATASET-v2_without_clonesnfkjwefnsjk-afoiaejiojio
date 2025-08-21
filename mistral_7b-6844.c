//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_CITIES 5
#define WEATHER_QUERY_LENGTH 50

typedef struct {
    char name[50];
    float temperature;
    char weather[20];
} City;

City cities[MAX_CITIES] = {
    {"Sunnyville", 25.5, "Sunny"},
    {"Rainyville", 12.3, "Rainy"},
    {"Snowville", 0.0, "Snowy"},
    {"Windyville", 15.2, "Windy"},
    {"Cloudville", 18.9, "Cloudy"}
};

void print_weather(City city) {
    printf("%s's weather is %s with a temperature of %.2f degrees Celsius.\n", city.name, city.weather, city.temperature);
}

void update_weather(City *city) {
    if (city->temperature > 25.0) {
        strcpy(city->weather, "Blazing Hot");
    } else if (city->temperature > 15.0) {
        strcpy(city->weather, "Warm and Sunny");
    } else if (city->temperature > 0.0) {
        strcpy(city->weather, "Cold and Cloudy");
    } else {
        strcpy(city->weather, "Frozen Tundra");
    }
}

int main() {
    srand(time(NULL));
    int query_index;
    City target_city;

    printf("--------------------------------------------------------\n");
    printf("| Welcome to the C Weather Simulation!                |\n");
    printf("| Type a city name and press enter to check the weather!|\n");
    printf("--------------------------------------------------------\n");

    while (1) {
        printf("\nEnter a city name (or 'quit' to exit): ");
        scanf("%s", WEATHER_QUERY_LENGTH);

        for (int i = 0; i < MAX_CITIES; i++) {
            if (strcmp(cities[i].name, WEATHER_QUERY_LENGTH) == 0) {
                target_city = cities[i];
                break;
            }
        }

        if (strcmp(WEATHER_QUERY_LENGTH, "quit") == 0) {
            printf("Goodbye! Have a great day!\n");
            break;
        }

        if (target_city.name[0] != '\0') {
            update_weather(&target_city);
            print_weather(target_city);
        } else {
            printf("City not found. Try again!\n");
        }

        if (rand() % 5 == 0) { // 20% chance of a weather change per city
            int random_city_index = rand() % MAX_CITIES;
            City random_city = cities[random_city_index];
            cities[random_city_index] = target_city;
            target_city = random_city;
        }
    }

    return 0;
}