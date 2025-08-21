//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WEATHER_TYPES 10
#define MAX_CITIES 10

typedef struct {
    char name[50];
    int temperature;
    int humidity;
    int pressure;
    int wind_speed;
    int weather_type;
} weather_data_t;

weather_data_t weather_data[MAX_CITIES];

void generate_weather_data(void);
void print_weather_data(void);

int main(void) {
    srand(time(NULL));

    generate_weather_data();

    print_weather_data();

    return 0;
}

void generate_weather_data(void) {
    int i, j;

    for (i = 0; i < MAX_CITIES; i++) {
        weather_data[i].temperature = (rand() % 100) - 50;
        weather_data[i].humidity = (rand() % 100) - 50;
        weather_data[i].pressure = (rand() % 1000) - 500;
        weather_data[i].wind_speed = (rand() % 100) - 50;
        weather_data[i].weather_type = (rand() % MAX_WEATHER_TYPES);

        for (j = 0; j < 3; j++) {
            weather_data[i].name[j] = 'A' + (rand() % 26);
        }
    }
}

void print_weather_data(void) {
    int i;

    for (i = 0; i < MAX_CITIES; i++) {
        printf("City: %s\n", weather_data[i].name);
        printf("Temperature: %d\n", weather_data[i].temperature);
        printf("Humidity: %d\n", weather_data[i].humidity);
        printf("Pressure: %d\n", weather_data[i].pressure);
        printf("Wind Speed: %d\n", weather_data[i].wind_speed);
        printf("Weather Type: %d\n", weather_data[i].weather_type);
    }
}