//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD 0.01745329251994329576923690768489

struct temperature_sensor {
    float temperature;
    float humidity;
    float pressure;
    float light;
    unsigned long last_update;
};

void init_temperature_sensor(struct temperature_sensor *sensor) {
    sensor->temperature = 0.0;
    sensor->humidity = 0.0;
    sensor->pressure = 0.0;
    sensor->light = 0.0;
    sensor->last_update = 0;
}

void update_temperature_sensor(struct temperature_sensor *sensor, float temperature, float humidity, float pressure, float light) {
    sensor->temperature = temperature;
    sensor->humidity = humidity;
    sensor->pressure = pressure;
    sensor->light = light;
    sensor->last_update = time(NULL);
}

void print_temperature_sensor(struct temperature_sensor *sensor) {
    printf("Temperature: %.2f C\n", sensor->temperature);
    printf("Humidity: %.2f %%\n", sensor->humidity);
    printf("Pressure: %.2f hPa\n", sensor->pressure);
    printf("Light: %.2f lux\n", sensor->light);
    printf("Last update: %ld seconds ago\n", time(NULL) - sensor->last_update);
}

int main() {
    struct temperature_sensor sensor;
    init_temperature_sensor(&sensor);
    while(1) {
        update_temperature_sensor(&sensor, rand() % 50 + 10, rand() % 100, rand() % 1000, rand() % 1000);
        sleep(5);
        print_temperature_sensor(&sensor);
    }
    return 0;
}