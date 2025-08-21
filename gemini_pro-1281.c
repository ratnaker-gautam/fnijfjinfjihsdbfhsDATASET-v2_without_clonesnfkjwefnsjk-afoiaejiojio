//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENSORS 10

typedef struct {
    int id;
    char name[32];
    float temperature;
    time_t timestamp;
} sensor_data;

typedef struct {
    int num_sensors;
    sensor_data sensors[MAX_SENSORS];
} sensor_data_collection;

int main() {
    // Initialize the sensor data collection
    sensor_data_collection data;
    data.num_sensors = 0;

    // Generate some random sensor data
    for (int i = 0; i < MAX_SENSORS; i++) {
        data.sensors[i].id = i;
        strcpy(data.sensors[i].name, "Sensor ");
        char id_str[4];
        sprintf(id_str, "%d", i);
        strcat(data.sensors[i].name, id_str);
        data.sensors[i].temperature = (float)rand() / (float)RAND_MAX * 100;
        data.sensors[i].timestamp = time(NULL);
    }

    // Print the sensor data
    printf("Sensor Data:\n");
    for (int i = 0; i < data.num_sensors; i++) {
        printf("Sensor ID: %d\n", data.sensors[i].id);
        printf("Sensor Name: %s\n", data.sensors[i].name);
        printf("Temperature: %.2f\n", data.sensors[i].temperature);
        printf("Timestamp: %s\n", ctime(&data.sensors[i].timestamp));
        printf("\n");
    }

    // Find the sensor with the highest temperature
    int max_id = -1;
    float max_temp = -1;
    for (int i = 0; i < data.num_sensors; i++) {
        if (data.sensors[i].temperature > max_temp) {
            max_id = data.sensors[i].id;
            max_temp = data.sensors[i].temperature;
        }
    }

    // Print the sensor with the highest temperature
    printf("Sensor with highest temperature:\n");
    printf("Sensor ID: %d\n", max_id);
    printf("Sensor Name: %s\n", data.sensors[max_id].name);
    printf("Temperature: %.2f\n", max_temp);
    printf("Timestamp: %s\n", ctime(&data.sensors[max_id].timestamp));

    return 0;
}