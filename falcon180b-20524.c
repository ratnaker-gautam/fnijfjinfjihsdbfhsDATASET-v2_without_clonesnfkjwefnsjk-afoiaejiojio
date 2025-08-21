//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>

#define NUM_SENSORS 10
#define SAMPLE_INTERVAL 5 // in seconds
#define ALERT_THRESHOLD 80 // in degrees Celsius
#define ALERT_DURATION 10 // in seconds

typedef struct {
    char name[20];
    double temperature;
    bool alert;
    time_t alert_start_time;
    time_t alert_end_time;
} Sensor;

Sensor sensors[NUM_SENSORS];

void init_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].alert = false;
        sensors[i].alert_start_time = 0;
        sensors[i].alert_end_time = 0;
    }
}

void read_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].temperature = rand() % 50 + 20; // simulate random temperature readings
        if (sensors[i].temperature >= ALERT_THRESHOLD) {
            sensors[i].alert = true;
            sensors[i].alert_start_time = time(NULL);
            sensors[i].alert_end_time = sensors[i].alert_start_time + ALERT_DURATION;
        } else {
            sensors[i].alert = false;
        }
    }
}

void print_sensors() {
    printf("Sensor Name\tTemperature (C)\tAlert\n");
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("%-20s\t%.2f\t%s\n", sensors[i].name, sensors[i].temperature, sensors[i].alert? "Yes" : "No");
    }
}

int main() {
    srand(time(NULL));
    init_sensors();

    while (true) {
        read_sensors();
        print_sensors();
        sleep(SAMPLE_INTERVAL);
    }

    return 0;
}