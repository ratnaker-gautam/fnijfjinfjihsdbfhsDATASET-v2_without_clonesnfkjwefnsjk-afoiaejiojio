//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOCATION "New York"
#define NUM_DAYS 30

typedef enum { Sunny, Rainy, Cloudy } Weather;

struct WeatherData {
    Weather condition;
    float temperature;
    time_t timestamp;
};

void print_weather(struct WeatherData data) {
    char *weather_str[] = { "Sunny", "Rainy", "Cloudy" };

    printf("\nCurrent Weather in %s:\n", LOCATION);
    printf("Condition: %s\n", weather_str[data.condition]);
    printf("Temperature: %.2f degrees Celsius\n", data.temperature);
}

Weather get_random_weather() {
    return (rand() % 3);
}

void store_weather_data(struct WeatherData *data, int index) {
    data[index].condition = get_random_weather();
    data[index].temperature = (float)rand() / RAND_MAX * 30.0 + 10.0;
    data[index].timestamp = time(NULL);
}

int main() {
    srand(time(NULL));

    struct WeatherData weather_data[NUM_DAYS];

    for (int i = 0; i < NUM_DAYS; i++) {
        store_weather_data(weather_data, i);
    }

    int day;
    char input[10];

    while (1) {
        printf("\nEnter a day number (0 to 29): ");
        scanf("%s", input);
        day = atoi(input);

        if (day < 0 || day >= NUM_DAYS) {
            printf("Invalid day number.\n");
            continue;
        }

        print_weather(weather_data[day]);
        break;
    }

    return 0;
}