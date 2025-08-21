//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_DATA_POINTS 100
#define MAX_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double temperature;
    time_t timestamp;
} SensorData;

int main() {
    int numSensors = 0;
    SensorData sensors[MAX_SENSORS];
    double currentTemperature;
    char input[MAX_SENSOR_NAME_LENGTH];

    // Initialize random seed
    srand(time(NULL));

    // Initialize sensors
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].name[0] = '\0';
        sensors[i].temperature = 0;
        sensors[i].timestamp = 0;
    }

    while (1) {
        // Prompt user to add a new sensor
        printf("Enter name of new sensor (or 'q' to quit): ");
        scanf("%s", input);

        if (strcmp(input, "q") == 0) {
            break;
        }

        if (numSensors >= MAX_SENSORS) {
            printf("Maximum number of sensors reached.\n");
            continue;
        }

        strcpy(sensors[numSensors].name, input);
        numSensors++;
    }

    while (1) {
        // Prompt user to enter temperature data for each sensor
        printf("Enter temperature data (sensor name followed by temperature in Celsius):\n");

        for (int i = 0; i < numSensors; i++) {
            printf("Sensor %d: ", i + 1);
            scanf("%s %lf", input, &currentTemperature);

            if (strcmp(input, sensors[i].name) == 0) {
                sensors[i].temperature = currentTemperature;
                sensors[i].timestamp = time(NULL);
            } else {
                printf("Invalid sensor name.\n");
            }
        }

        // Display current temperature data
        printf("\nCurrent temperature data:\n");
        for (int i = 0; i < numSensors; i++) {
            if (sensors[i].temperature!= 0) {
                printf("Sensor %s: %.2lf°C at %s\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].timestamp));
            }
        }

        sleep(5);
    }

    return 0;
}