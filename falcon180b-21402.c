//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_SENSOR_NUM 4
#define SENSOR_NAME_LEN 32
#define TEMP_MAX 100
#define TEMP_MIN -100
#define TEMP_THRESHOLD 5
#define TEMP_ALERT_DURATION 5
#define TEMP_ALERT_INTERVAL 1
#define TEMP_ALERT_BEEP_FREQ 1000
#define TEMP_ALERT_BEEP_DURATION 200
#define TEMP_ALERT_BEEP_INTERVAL 50

typedef struct {
    char name[SENSOR_NAME_LEN];
    int temp;
    int temp_alert;
    time_t last_alert_time;
} sensor_t;

sensor_t sensors[MAX_SENSOR_NUM];

void init_sensors() {
    for (int i = 0; i < MAX_SENSOR_NUM; i++) {
        sensors[i].temp = 0;
        sensors[i].temp_alert = 0;
        sensors[i].last_alert_time = 0;
    }
}

void read_sensors() {
    for (int i = 0; i < MAX_SENSOR_NUM; i++) {
        sensors[i].temp = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
        sensors[i].temp_alert = 0;
    }
}

void print_sensors() {
    for (int i = 0; i < MAX_SENSOR_NUM; i++) {
        printf("Sensor %d: %s, Temperature: %d°C, Alert: %s\n", i + 1, sensors[i].name, sensors[i].temp, sensors[i].temp_alert? "ON" : "OFF");
    }
}

void alert_sensor(int sensor_num, int duration) {
    sensors[sensor_num].temp_alert = 1;
    sensors[sensor_num].last_alert_time = time(NULL);
    printf("Alert for sensor %d: Temperature out of range!\n", sensor_num + 1);
    for (int i = 0; i < duration; i++) {
        printf("Beep!\n");
        usleep(TEMP_ALERT_BEEP_INTERVAL);
    }
    sensors[sensor_num].temp_alert = 0;
}

int main() {
    init_sensors();
    read_sensors();

    while (true) {
        print_sensors();
        usleep(1000000); // 1 second

        for (int i = 0; i < MAX_SENSOR_NUM; i++) {
            if (sensors[i].temp_alert) {
                if (difftime(time(NULL), sensors[i].last_alert_time) >= TEMP_ALERT_DURATION) {
                    sensors[i].temp_alert = 0;
                }
            }
        }
    }

    return 0;
}