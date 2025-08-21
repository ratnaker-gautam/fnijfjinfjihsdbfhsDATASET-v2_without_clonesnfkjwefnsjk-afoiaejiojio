//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

#define MAX_SENSORS 4

typedef struct {
    char name[50];
    float temp;
    float threshold;
    int alert;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors;
int alert_count;

void init_sensors() {
    num_sensors = 0;
    alert_count = 0;
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].temp = 0;
        sensors[i].threshold = 0;
        sensors[i].alert = FALSE;
    }
}

void add_sensor(char* name, float threshold) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].threshold = threshold;
    sensors[num_sensors].alert = FALSE;
    num_sensors++;
}

void update_sensor(int index, float temp) {
    if (index >= num_sensors) {
        printf("Error: Sensor index out of range.\n");
        return;
    }
    if (temp >= sensors[index].threshold) {
        sensors[index].alert = TRUE;
        alert_count++;
    } else {
        sensors[index].alert = FALSE;
    }
    sensors[index].temp = temp;
}

void display_sensors() {
    printf("Name\tTemp\tThreshold\tAlert\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s\t%.2f\t%.2f\t%s\n", sensors[i].name, sensors[i].temp, sensors[i].threshold, sensors[i].alert? "Yes" : "No");
    }
    printf("\n");
}

void clear_alerts() {
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].alert = FALSE;
    }
    alert_count = 0;
}

int main() {
    init_sensors();
    add_sensor("CPU", 70);
    add_sensor("GPU", 80);
    add_sensor("HDD", 45);
    add_sensor("PSU", 50);

    while (TRUE) {
        display_sensors();
        sleep(5);
    }

    return 0;
}