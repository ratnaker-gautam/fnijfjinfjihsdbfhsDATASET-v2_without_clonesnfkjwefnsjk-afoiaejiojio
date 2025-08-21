//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SIZE 100

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    char name[20];
    double temperature, humidity, pressure;
} Weather;

typedef struct {
    Vector3D position;
    Weather current;
    double wind_speed, wind_direction;
} WeatherStation;

WeatherStation weather_stations[SIZE];

void generate_weather(WeatherStation *station) {
    station->current.temperature = rand() % 30 + 10;
    station->current.humidity = rand() % 50 + 50;
    station->current.pressure = 1013.0 + rand() % 10;
    station->wind_speed = rand() % 20 + 1;
    station->wind_direction = M_PI * (rand() % 4 + 1) / 2;
}

void simulate_weather() {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        generate_weather(&weather_stations[i]);
        printf("Station %d:\n", i + 1);
        printf("Position: (%lf, %lf, %lf)\n", weather_stations[i].position.x, weather_stations[i].position.y, weather_stations[i].position.z);
        printf("Temperature: %.2f degrees Celsius\n", weather_stations[i].current.temperature);
        printf("Humidity: %.2f%%\n", weather_stations[i].current.humidity);
        printf("Pressure: %.2f hPa\n", weather_stations[i].current.pressure);
        printf("Wind: %.2f m/s, %s\n", weather_stations[i].wind_speed, (weather_stations[i].wind_direction > 0) ? "East" : "West");
        printf("\n");
    }
}

int main() {
    for (int i = 0; i < SIZE; i++) {
        weather_stations[i].position.x = (double) (i % 10) * 100 + rand() % 100;
        weather_stations[i].position.y = (double) (i / 10) * 100 + rand() % 100;
        weather_stations[i].position.z = sin(i / 10.0) * 100 + rand() % 50;
        generate_weather(&weather_stations[i]);
    }

    simulate_weather();

    return 0;
}