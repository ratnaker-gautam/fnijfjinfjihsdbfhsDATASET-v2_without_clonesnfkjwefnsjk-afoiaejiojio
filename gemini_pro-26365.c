//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <stdbool.h>

#define MAX_SENSORS 10
#define MAX_READINGS 100000

struct sensor {
        int id;
        float temperature;
        struct timeval timestamp;
};

struct sensor_list {
        struct sensor sensors[MAX_SENSORS];
        int num_sensors;
};

struct sensor_list sensor_list;

void add_sensor(int id) {
        if (sensor_list.num_sensors >= MAX_SENSORS) {
                printf("Error: Too many sensors\n");
                return;
        }

        sensor_list.sensors[sensor_list.num_sensors].id = id;
        sensor_list.num_sensors++;
}

void delete_sensor(int id) {
        int i;

        for (i = 0; i < sensor_list.num_sensors; i++) {
                if (sensor_list.sensors[i].id == id) {
                        break;
                }
        }

        if (i == sensor_list.num_sensors) {
                printf("Error: Sensor not found\n");
                return;
        }

        for (; i < sensor_list.num_sensors - 1; i++) {
                sensor_list.sensors[i] = sensor_list.sensors[i + 1];
        }

        sensor_list.num_sensors--;
}

void read_temperature(int id) {
        int i;

        for (i = 0; i < sensor_list.num_sensors; i++) {
                if (sensor_list.sensors[i].id == id) {
                        break;
                }
        }

        if (i == sensor_list.num_sensors) {
                printf("Error: Sensor not found\n");
                return;
        }

        sensor_list.sensors[i].temperature = (float) (rand() % 100) / 10;
        gettimeofday(&sensor_list.sensors[i].timestamp, NULL);
}

void print_sensor_data(int id) {
        int i;

        for (i = 0; i < sensor_list.num_sensors; i++) {
                if (sensor_list.sensors[i].id == id) {
                        break;
                }
        }

        if (i == sensor_list.num_sensors) {
                printf("Error: Sensor not found\n");
                return;
        }

        printf("Sensor %d: %.1f degrees Celsius\n", id, sensor_list.sensors[i].temperature);
        printf("Timestamp: %ld.%06ld\n", sensor_list.sensors[i].timestamp.tv_sec, sensor_list.sensors[i].timestamp.tv_usec);
}

void print_all_sensor_data() {
        int i;

        for (i = 0; i < sensor_list.num_sensors; i++) {
                printf("Sensor %d: %.1f degrees Celsius\n", sensor_list.sensors[i].id, sensor_list.sensors[i].temperature);
                printf("Timestamp: %ld.%06ld\n", sensor_list.sensors[i].timestamp.tv_sec, sensor_list.sensors[i].timestamp.tv_usec);
        }
}

int main() {
        int i;

        srand(time(NULL));

        for (i = 0; i < 10; i++) {
                add_sensor(i);
        }

        for (i = 0; i < MAX_READINGS; i++) {
                read_temperature(rand() % 10);
        }

        print_all_sensor_data();

        return 0;
}