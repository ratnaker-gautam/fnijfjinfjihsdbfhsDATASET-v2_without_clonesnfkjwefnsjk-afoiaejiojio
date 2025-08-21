//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

typedef struct Weather {
    double temperature;
    double humidity;
    double pressure;
} Weather;

Weather *weather_data;

void generate_random_weather_data(Weather *data) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        data[i].temperature = rand() % 30 + 5.0;
        data[i].humidity = (double) rand() / RAND_MAX * 100.0;
        data[i].pressure = rand() % 1001 + 990.0;
    }
}

void print_weather_data(Weather data) {
    printf("Temperature: %.2f\n", data.temperature);
    printf("Humidity: %.2f\n", data.humidity);
    printf("Pressure: %.2f\n", data.pressure);
}

void find_min_max_average(Weather *data) {
    double min_temp = data[0].temperature;
    double max_temp = data[0].temperature;
    double sum = 0.0;

    for (int i = 0; i < SIZE; i++) {
        if (data[i].temperature < min_temp) {
            min_temp = data[i].temperature;
        }
        if (data[i].temperature > max_temp) {
            max_temp = data[i].temperature;
        }
        sum += data[i].temperature;
    }

    double avg = sum / SIZE;
    printf("Minimum temperature: %.2f\n", min_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Average temperature: %.2f\n", avg);
}

int main() {
    weather_data = (Weather *) malloc(SIZE * sizeof(Weather));

    if (weather_data == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return 1;
    }

    generate_random_weather_data(weather_data);

    for (int i = 0; i < 5; i++) {
        Weather current_weather = weather_data[i];
        print_weather_data(current_weather);
    }

    find_min_max_average(weather_data);

    free(weather_data);

    return 0;
}