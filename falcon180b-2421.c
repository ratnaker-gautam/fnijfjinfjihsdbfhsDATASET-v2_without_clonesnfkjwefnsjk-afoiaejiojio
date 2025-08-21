//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Weather {
    int temperature;
    int humidity;
    int windSpeed;
};

// Function to initialize weather variables
void initWeather(struct Weather* weather) {
    weather->temperature = rand() % 40 + 10;
    weather->humidity = rand() % 100;
    weather->windSpeed = rand() % 20 + 1;
}

// Function to print weather conditions
void printWeather(struct Weather* weather) {
    printf("Temperature: %d degrees Celsius\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind Speed: %d km/h\n", weather->windSpeed);
}

// Function to simulate weather changes
void simulateWeather(struct Weather* weather) {
    int temperatureChange = rand() % 10 - 5;
    int humidityChange = rand() % 10 - 5;
    int windSpeedChange = rand() % 10 - 5;

    weather->temperature += temperatureChange;
    if (weather->temperature < 0) {
        weather->temperature = 0;
    } else if (weather->temperature > 40) {
        weather->temperature = 40;
    }

    weather->humidity += humidityChange;
    if (weather->humidity < 0) {
        weather->humidity = 0;
    } else if (weather->humidity > 100) {
        weather->humidity = 100;
    }

    weather->windSpeed += windSpeedChange;
    if (weather->windSpeed < 1) {
        weather->windSpeed = 1;
    }
}

// Function to simulate a day of weather changes
void simulateDay(struct Weather* weather) {
    for (int i = 0; i < 24; i++) {
        simulateWeather(weather);
        printWeather(weather);
        sleep(60); // Sleep for 1 minute between each weather update
    }
}

int main() {
    srand(time(NULL));

    struct Weather weather;
    initWeather(&weather);

    printf("Welcome to the Weather Simulation!\n");
    printf("The current weather conditions are:\n");
    printWeather(&weather);

    simulateDay(&weather);

    return 0;
}