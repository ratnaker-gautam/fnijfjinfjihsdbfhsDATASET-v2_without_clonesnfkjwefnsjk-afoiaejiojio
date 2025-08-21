//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_WEATHERS 5
#define NUM_DAYS 30

// Weather conditions
enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    STORMY
};

// Weather data for each city
struct city {
    char name[20];
    int weather[NUM_DAYS];
};

// Function to generate random weather data
void generate_weather(struct city *cities, int num_cities) {
    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < NUM_DAYS; j++) {
            int rand_weather = rand() % NUM_WEATHERS;
            cities[i].weather[j] = rand_weather;
        }
    }
}

// Function to print weather forecast
void print_forecast(struct city *cities, int num_cities) {
    printf("Weather Forecast:\n");
    for (int i = 0; i < num_cities; i++) {
        printf("\n%s:\n", cities[i].name);
        for (int j = 0; j < NUM_DAYS; j++) {
            switch (cities[i].weather[j]) {
                case SUNNY:
                    printf("Day %d: Sunny\n", j + 1);
                    break;
                case CLOUDY:
                    printf("Day %d: Cloudy\n", j + 1);
                    break;
                case RAINY:
                    printf("Day %d: Rainy\n", j + 1);
                    break;
                case SNOWY:
                    printf("Day %d: Snowy\n", j + 1);
                    break;
                case STORMY:
                    printf("Day %d: Stormy\n", j + 1);
                    break;
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL));

    struct city cities[NUM_CITIES];
    generate_weather(cities, NUM_CITIES);
    print_forecast(cities, NUM_CITIES);

    return 0;
}