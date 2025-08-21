//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SENSORS 10
#define SENSOR_INTERVAL 5 //seconds

struct sensor_data {
    int id;
    int value;
    time_t last_update;
};

//initialize sensor data
void init_sensors(struct sensor_data* sensors) {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].id = i;
        sensors[i].value = 0;
        sensors[i].last_update = time(NULL);
    }
}

//update sensor data
void update_sensors(struct sensor_data* sensors) {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].value += (rand() % 10);
        sensors[i].last_update = time(NULL);
    }
}

//print sensor data
void print_sensors(struct sensor_data* sensors) {
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("Sensor %d: %d\n", sensors[i].id, sensors[i].value);
    }
}

//main loop
int main() {
    struct sensor_data sensors[NUM_SENSORS];
    init_sensors(sensors);

    while (1) {
        update_sensors(sensors);
        print_sensors(sensors);
        sleep(SENSOR_INTERVAL);
    }

    return 0;
}