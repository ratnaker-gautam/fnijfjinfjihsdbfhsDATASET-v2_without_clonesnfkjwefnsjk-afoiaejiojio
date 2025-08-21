//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    float current_temp;
    float threshold_temp;
    int is_alert_on;
} sensor_t;

void init_sensor(sensor_t* sensor, char* name, float threshold_temp) {
    strcpy(sensor->name, name);
    sensor->current_temp = 0;
    sensor->threshold_temp = threshold_temp;
    sensor->is_alert_on = 0;
}

void set_threshold_temp(sensor_t* sensor, float threshold_temp) {
    sensor->threshold_temp = threshold_temp;
}

void set_alert_on(sensor_t* sensor, int is_alert_on) {
    sensor->is_alert_on = is_alert_on;
}

void update_temp(sensor_t* sensor, float new_temp) {
    sensor->current_temp = new_temp;
}

int is_alert_triggered(sensor_t* sensor) {
    return (sensor->current_temp >= sensor->threshold_temp && sensor->is_alert_on);
}

void print_sensors(sensor_t sensors[], int num_sensors) {
    printf("Name\tCurrent Temp\tThreshold Temp\tAlert\n");
    for(int i=0; i<num_sensors; i++) {
        printf("%s\t%f\t%f\t%s\n", sensors[i].name, sensors[i].current_temp, sensors[i].threshold_temp, is_alert_triggered(&sensors[i])? "On" : "Off");
    }
}

void simulate_sensors(sensor_t sensors[], int num_sensors) {
    for(int i=0; i<num_sensors; i++) {
        sensors[i].current_temp += 0.1;
    }
}

int main() {
    sensor_t sensors[MAX_SENSORS];
    int num_sensors = 0;

    init_sensor(&sensors[num_sensors], "CPU", 70.0);
    num_sensors++;
    set_threshold_temp(&sensors[num_sensors-1], 75.0);
    set_alert_on(&sensors[num_sensors-1], 1);

    init_sensor(&sensors[num_sensors], "GPU", 80.0);
    num_sensors++;
    set_threshold_temp(&sensors[num_sensors-1], 85.0);
    set_alert_on(&sensors[num_sensors-1], 1);

    while(1) {
        simulate_sensors(sensors, num_sensors);
        print_sensors(sensors, num_sensors);
        sleep(1);
    }

    return 0;
}