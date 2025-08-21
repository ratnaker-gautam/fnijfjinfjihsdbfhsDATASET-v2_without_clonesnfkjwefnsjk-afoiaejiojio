//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the maximum number of weather conditions
#define MAX_WEATHER_CONDITIONS 6

// define the weather conditions
enum weather_conditions {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM,
    SNOWY,
    FOGGY
};

// define the weather conditions descriptions
char *weather_conditions_descriptions[] = {
    "sunny",
    "cloudy",
    "rainy",
    "thunderstorm",
    "snowy",
    "foggy"
};

// define the weather conditions icons
char *weather_conditions_icons[] = {
    "☀",
    "☁",
    "☔",
    "⚡",
    "❄",
    "☁"
};

// define the structure for the weather data
typedef struct {
    enum weather_conditions condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_data;

// define the function prototypes
void generate_weather_data(weather_data *data);
void print_weather_data(weather_data data);

// define the main function
int main() {
    srand(time(NULL));

    // define the initial weather data
    weather_data current_weather = {SUNNY, rand() % 101, rand() % 101, rand() % 101};

    // print the initial weather data
    printf("Initial weather: ");
    print_weather_data(current_weather);

    // simulate the weather changes
    for (int i = 0; i < 10; i++) {
        weather_data new_weather = {0, 0, 0, 0};
        generate_weather_data(&new_weather);
        printf("\nWeather change #%d: ", i + 1);
        print_weather_data(new_weather);
        current_weather = new_weather;
    }

    return 0;
}

// define the function to generate random weather data
void generate_weather_data(weather_data *data) {
    data->condition = (enum weather_conditions)rand() % MAX_WEATHER_CONDITIONS;
    data->temperature = rand() % 101;
    data->humidity = rand() % 101;
    data->wind_speed = rand() % 101;
}

// define the function to print the weather data
void print_weather_data(weather_data data) {
    printf("Weather: %s\n", weather_conditions_descriptions[data.condition]);
    printf("Temperature: %d°C\n", data.temperature);
    printf("Humidity: %d%%\n", data.humidity);
    printf("Wind speed: %d km/h\n", data.wind_speed);
}