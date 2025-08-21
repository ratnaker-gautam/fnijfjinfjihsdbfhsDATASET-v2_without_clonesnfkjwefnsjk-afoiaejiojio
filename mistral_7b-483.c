//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITIES_COUNT 5

typedef struct {
    char name[20];
    double temperature;
    double humidity;
} City;

City cities[CITIES_COUNT];

void print_city_data(City city) {
    printf("%s: Temperature %.2f°C, Humidity %.2f%%\n", city.name, city.temperature, city.humidity * 100.0);
}

City generate_random_city_data() {
    City city;
    city.temperature = (rand() % 30) + 10.0;
    city.humidity = (rand() % 20) / 10.0 + 0.5;
    strcpy(city.name, "City");
    int i;
    for (i = 0; i < 10; i++)
        city.name[i + strlen(city.name)] = 'A' + rand() % 26;
    city.name[strlen(city.name) + 1] = '\0';
    return city;
}

void simulate_weather(City* cities, int cities_count) {
    srand(time(NULL));

    printf("\nWeather simulation:\n");

    for (int i = 0; i < cities_count; i++) {
        cities[i] = generate_random_city_data();
        print_city_data(cities[i]);
    }

    for (int i = 0; i < cities_count; i++) {
        cities[i].temperature += (rand() % 5) - 2.5;
        cities[i].humidity += (rand() % 5) / 10.0;

        if (cities[i].temperature > 35.0)
            printf("\n%s: Heat wave! Temperature has reached %.2f°C!\n", cities[i].name, cities[i].temperature);
        if (cities[i].temperature < 0.0)
            printf("\n%s: Freezing temperatures! Temperature has dropped to %.2f°C!\n", cities[i].name, cities[i].temperature);
        if (cities[i].humidity > 0.85)
            printf("\n%s: High humidity alert! Humidity has reached %.2f%%!\n", cities[i].name, cities[i].humidity * 100.0);

        print_city_data(cities[i]);
    }
}

int main() {
    simulate_weather(cities, CITIES_COUNT);

    return 0;
}