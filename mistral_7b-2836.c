//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5

typedef struct {
    int temperature;
    int humidity;
    int precipitation;
} Weather;

Weather weather[SIZE];

void randomize_weather(Weather* weather) {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        weather[i].temperature = rand() % 40 + 10;
        weather[i].humidity = rand() % 101;
        weather[i].precipitation = rand() % 11;
    }
}

void print_weather(Weather weather) {
    printf("Day %d:\n", weather.temperature);
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d %%\n", weather.humidity);
    printf("Precipitation: %d mm\n", weather.precipitation);
}

int main() {
    randomize_weather(weather);

    for (int i = 0; i < SIZE; i++) {
        printf("---------------------------------\n");
        print_weather(weather[i]);
        for (int j = i + 1; j < SIZE; j++) {
            int temp_diff = weather[i].temperature - weather[j].temperature;
            int humid_diff = weather[i].humidity - weather[j].humidity;
            int precip_diff = weather[i].precipitation - weather[j].precipitation;

            if (temp_diff > 5 || temp_diff < -5) {
                int temp_swap = weather[i].temperature;
                weather[i].temperature = weather[j].temperature;
                weather[j].temperature = temp_swap;
            }

            if (humid_diff > 15 || humid_diff < -15) {
                int humid_swap = weather[i].humidity;
                weather[i].humidity = weather[j].humidity;
                weather[j].humidity = humid_swap;
            }

            if (precip_diff > 3 || precip_diff < -3) {
                int precip_swap = weather[i].precipitation;
                weather[i].precipitation = weather[j].precipitation;
                weather[j].precipitation = precip_swap;
            }
        }
    }

    for (int i = 0; i < SIZE; i++) {
        print_weather(weather[i]);
    }

    return 0;
}