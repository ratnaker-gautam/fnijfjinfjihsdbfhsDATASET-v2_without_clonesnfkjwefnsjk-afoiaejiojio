//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER_TYPES 10
#define MAX_CITIES 5

typedef struct {
    char *name;
    int temperature;
    char *weather;
} weather_data_t;

weather_data_t weather_data[MAX_WEATHER_TYPES][MAX_CITIES];

void init_weather_data(void);
void print_weather_forecast(void);
void update_weather(int city_id, int weather_type);

int main(void) {
    init_weather_data();

    while (1) {
        print_weather_forecast();
        update_weather(get_random_city_id(), get_random_weather_type());
    }

    return 0;
}

void init_weather_data(void) {
    int i, j;

    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            weather_data[i][j].name = (char *)malloc(20 * sizeof(char));
            weather_data[i][j].temperature = get_random_temperature();
            weather_data[i][j].weather = (char *)malloc(20 * sizeof(char));

            sprintf(weather_data[i][j].name, "City %d", j + 1);
            sprintf(weather_data[i][j].weather, "Weather %d", i + 1);
        }
    }
}

void print_weather_forecast(void) {
    int i, j;

    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            printf("%s: %d°C, %s\n", weather_data[i][j].name, weather_data[i][j].temperature, weather_data[i][j].weather);
        }
    }
}

void update_weather(int city_id, int weather_type) {
    int i, j;

    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            if (city_id == j + 1) {
                weather_data[i][j].weather[0] = 'S';
                weather_data[i][j].weather[1] = 'u';
                weather_data[i][j].weather[2] = 'n';
                weather_data[i][j].weather[3] = 'd';
                weather_data[i][j].weather[4] = 'a';
                weather_data[i][j].weather[5] = 'y';

                return;
            }
        }
    }
}

int get_random_city_id(void) {
    int id = (int)random() % MAX_CITIES;
    return id;
}

int get_random_weather_type(void) {
    int type = (int)random() % MAX_WEATHER_TYPES;
    return type;
}

int get_random_temperature(void) {
    int temperature = (int)random() % 30 + 20;
    return temperature;
}