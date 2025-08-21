//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 10
#define MAX_DAYS 365

typedef struct {
    char name[20];
    double latitude;
    double longitude;
    int weather[MAX_DAYS]; // 0 = sunny, 1 = cloudy, 2 = rainy, 3 = snowy
} City;

int main() {
    srand(time(NULL));

    // Initialize cities
    City cities[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].name[0] = '\0';
        cities[i].latitude = 0;
        cities[i].longitude = 0;
        for (int j = 0; j < MAX_DAYS; j++) {
            cities[i].weather[j] = rand() % 4; // Randomly assign weather
        }
    }

    // Get user input for number of cities and weather types
    int num_cities, num_weather_types;
    printf("Enter the number of cities: ");
    scanf("%d", &num_cities);
    printf("Enter the number of weather types: ");
    scanf("%d", &num_weather_types);

    // Get user input for city names, latitudes, and longitudes
    for (int i = 0; i < num_cities; i++) {
        printf("Enter the name of city %d: ", i + 1);
        scanf("%s", cities[i].name);

        printf("Enter the latitude of city %s: ", cities[i].name);
        scanf("%lf", &cities[i].latitude);

        printf("Enter the longitude of city %s: ", cities[i].name);
        scanf("%lf", &cities[i].longitude);
    }

    // Get user input for weather types
    char weather_types[num_weather_types][20];
    for (int i = 0; i < num_weather_types; i++) {
        printf("Enter weather type %d: ", i + 1);
        scanf("%s", weather_types[i]);
    }

    // Simulate weather for each city and day
    for (int day = 1; day <= MAX_DAYS; day++) {
        for (int i = 0; i < num_cities; i++) {
            int weather_index = cities[i].weather[day - 1] % num_weather_types;
            printf("%s: %s\n", cities[i].name, weather_types[weather_index]);
        }
    }

    return 0;
}