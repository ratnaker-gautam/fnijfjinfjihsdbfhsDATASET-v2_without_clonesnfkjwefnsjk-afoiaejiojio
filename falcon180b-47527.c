//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SENSORS 4
#define MAX_SAMPLES 100
#define MIN_INTERVAL 500

struct sensor {
    char name[32];
    float temperature;
    time_t last_sample;
};

void read_sensors(struct sensor *sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].temperature = rand() % 40 + 20;
        sensors[i].last_sample = time(NULL);
    }
}

void print_sensors(struct sensor *sensors, int num_sensors) {
    printf("Sensor\tTemperature\tLast Sampled\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s\t%.2f\t%s\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_sample));
    }
}

int main() {
    srand(time(NULL));

    struct sensor sensors[MAX_SENSORS] = {{"CPU", 0}, {"GPU", 0}, {"HDD", 0}, {"RAM", 0}};
    int num_sensors = 4;

    while (1) {
        read_sensors(sensors, num_sensors);
        print_sensors(sensors, num_sensors);

        for (int i = 0; i < num_sensors; i++) {
            if (sensors[i].temperature > 60) {
                printf("WARNING: %s temperature is high!\n", sensors[i].name);
            }
        }

        sleep(MIN_INTERVAL);
    }

    return 0;
}