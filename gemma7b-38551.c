//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSOR_NUMBER 10

typedef struct Sensor {
    int sensor_id;
    char status;
    char data[1024];
} Sensor;

Sensor sensors[MAX_SENSOR_NUMBER];

void update_sensor_status(int sensor_id, char status) {
    sensors[sensor_id].status = status;
}

void analyze_sensor_data(int sensor_id) {
    printf("Sensor %d: ", sensors[sensor_id].sensor_id);

    if (sensors[sensor_id].status == 'A') {
        printf("Active\n");
    } else if (sensors[sensor_id].status == 'I') {
        printf("Inactive\n");
    }

    printf("Data: %s\n", sensors[sensor_id].data);
}

void detect_intrusion() {
    for (int i = 0; i < MAX_SENSOR_NUMBER; i++) {
        if (sensors[i].status == 'A' && sensors[i].data[0] == 'H') {
            printf("Intrusion detected at Sensor %d!\n", sensors[i].sensor_id);
        }
    }
}

int main() {
    // Initialize sensors
    for (int i = 0; i < MAX_SENSOR_NUMBER; i++) {
        sensors[i].sensor_id = i + 1;
        sensors[i].status = 'I';
    }

    // Update sensor status
    update_sensor_status(3, 'A');
    update_sensor_status(5, 'A');

    // Analyze sensor data
    analyze_sensor_data(3);
    analyze_sensor_data(5);

    // Detect intrusion
    detect_intrusion();

    return 0;
}