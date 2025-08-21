//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_DATA_SIZE 2

typedef struct {
    char name[32];
    int temp;
    int humidity;
} temp_sensor_data_t;

temp_sensor_data_t temp_sensors[MAX_TEMP_SENSORS];
int num_temp_sensors;

void add_temp_sensor(char* name) {
    if (num_temp_sensors >= MAX_TEMP_SENSORS) {
        printf("ERROR: Maximum number of temperature sensors reached.\n");
        return;
    }

    strncpy(temp_sensors[num_temp_sensors].name, name, 32);
    temp_sensors[num_temp_sensors].temp = rand() % 100;
    temp_sensors[num_temp_sensors].humidity = rand() % 100;

    num_temp_sensors++;
}

int main() {
    srand(time(NULL));

    add_temp_sensor("Cyberpunk City");
    add_temp_sensor("Neon Alley");
    add_temp_sensor("Tech Plaza");
    add_temp_sensor("Hacker's Den");
    add_temp_sensor("Virtual Reality Zone");

    while (1) {
        printf("\n");
        printf("================================================\n");
        printf("Cyberpunk Temperature Monitor v1.0\n");
        printf("================================================\n\n");

        for (int i = 0; i < num_temp_sensors; i++) {
            printf("Temperature Sensor %d: %s\n", i + 1, temp_sensors[i].name);
            printf("Temperature: %d°C\n", temp_sensors[i].temp);
            printf("Humidity: %d%%\n\n", temp_sensors[i].humidity);
        }

        printf("Press any key to update temperature readings...\n");
        getchar();

        for (int i = 0; i < num_temp_sensors; i++) {
            temp_sensors[i].temp = rand() % 100;
            temp_sensors[i].humidity = rand() % 100;
        }
    }

    return 0;
}