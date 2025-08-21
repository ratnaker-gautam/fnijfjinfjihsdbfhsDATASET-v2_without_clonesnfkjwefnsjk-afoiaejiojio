//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
} weather_t;

typedef struct {
    char name[20];
    weather_t weather;
    int temperature;
    int humidity;
    int wind_speed;
} city_t;

void generate_weather(city_t *city) {
    srand(time(NULL));
    city->weather = (weather_t)(rand() % 4);
    city->temperature = (rand() % 30) + 10;
    city->humidity = (rand() % 50) + 50;
    city->wind_speed = (rand() % 20) + 10;
}

void print_weather(const city_t *city) {
    const char *weather_strs[] = {
        "SUNNY",
        "CLOUDY",
        "RAINY",
        "SNOWY"
    };
    printf("%s: %s, %d°C, %d%% humidity, %dkm/h wind\n",
        city->name,
        weather_strs[city->weather],
        city->temperature,
        city->humidity,
        city->wind_speed
    );
}

int main() {
    city_t london = {"London", SUNNY, 15, 60, 15};
    city_t new_york = {"New York", CLOUDY, 10, 70, 20};
    city_t tokyo = {"Tokyo", RAINY, 20, 80, 10};
    city_t moscow = {"Moscow", SNOWY, 0, 90, 5};

    generate_weather(&london);
    print_weather(&london);

    generate_weather(&new_york);
    print_weather(&new_york);

    generate_weather(&tokyo);
    print_weather(&tokyo);

    generate_weather(&moscow);
    print_weather(&moscow);

    return 0;
}