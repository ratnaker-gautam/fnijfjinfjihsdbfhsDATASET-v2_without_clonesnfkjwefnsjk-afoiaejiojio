//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>

#define MAX_LOG_SIZE 1024
#define MAX_NUM_SENSORS 10

typedef struct Sensor {
    char name[20];
    int sensor_type;
    char* sensor_data;
    int sensor_status;
} Sensor;

Sensor sensors[MAX_NUM_SENSORS];

void log_event(char* event_type, char* event_details) {
    FILE* log_file = fopen("intrusion_log.txt", "a");
    fprintf(log_file, "%s, %s\n", event_type, event_details);
    fclose(log_file);
}

void check_sensors() {
    for (int i = 0; i < MAX_NUM_SENSORS; i++) {
        switch (sensors[i].sensor_type) {
            case 1: // Temperature sensor
                if (sensors[i].sensor_data > sensors[i].sensor_status) {
                    sensors[i].sensor_status = sensors[i].sensor_data;
                    log_event("High temperature", sensors[i].name);
                }
                break;
            case 2: // Motion sensor
                if (strcmp(sensors[i].sensor_data, "Motion detected") == 0) {
                    sensors[i].sensor_status = 1;
                    log_event("Motion detected", sensors[i].name);
                }
                break;
            case 3: // Door sensor
                if (strcmp(sensors[i].sensor_data, "Door open") == 0) {
                    sensors[i].sensor_status = 1;
                    log_event("Door open", sensors[i].name);
                }
                break;
        }
    }
}

int main() {
    // Initialize sensors
    for (int i = 0; i < MAX_NUM_SENSORS; i++) {
        sensors[i].name[0] = '\0';
        sensors[i].sensor_type = 0;
        sensors[i].sensor_data = NULL;
        sensors[i].sensor_status = 0;
    }

    // Check sensors periodically
    while (1) {
        check_sensors();
        sleep(1);
    }

    return 0;
}