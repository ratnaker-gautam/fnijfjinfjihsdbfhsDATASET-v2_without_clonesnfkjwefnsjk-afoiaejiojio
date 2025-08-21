//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define MAX_SENSORS 10
#define MAX_ACTUATORS 10

typedef struct {
    int id;
    char name[20];
    int value;
} sensor_t;

typedef struct {
    int id;
    char name[20];
} actuator_t;

sensor_t sensors[MAX_SENSORS];
actuator_t actuators[MAX_ACTUATORS];

int num_sensors = 0;
int num_actuators = 0;

void *sensor_thread(void *arg) {
    int i;
    for (i = 0; i < num_sensors; i++) {
        sensors[i].value = rand() % 100;
        printf("Sensor %d (%s) value: %d\n", sensors[i].id, sensors[i].name, sensors[i].value);
        sleep(1);
    }
    return NULL;
}

void *actuator_thread(void *arg) {
    int i;
    for (i = 0; i < num_actuators; i++) {
        printf("Actuator %d (%s) activated.\n", actuators[i].id, actuators[i].name);
        sleep(1);
    }
    return NULL;
}

int main() {
    int i;
    srand(time(NULL));

    // Initialize sensors
    num_sensors = 0;
    sensors[num_sensors].id = 1;
    strcpy(sensors[num_sensors].name, "Temperature");
    num_sensors++;

    sensors[num_sensors].id = 2;
    strcpy(sensors[num_sensors].name, "Humidity");
    num_sensors++;

    // Initialize actuators
    num_actuators = 0;
    actuators[num_actuators].id = 1;
    strcpy(actuators[num_actuators].name, "Fan");
    num_actuators++;

    actuators[num_actuators].id = 2;
    strcpy(actuators[num_actuators].name, "Light");
    num_actuators++;

    // Create threads
    pthread_t sensor_id;
    pthread_t actuator_id;

    pthread_create(&sensor_id, NULL, sensor_thread, NULL);
    pthread_create(&actuator_id, NULL, actuator_thread, NULL);

    // Join threads
    pthread_join(sensor_id, NULL);
    pthread_join(actuator_id, NULL);

    return 0;
}