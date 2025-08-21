//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 50

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double temperature;
} Sensor;

int main() {
    int numSensors = 0;
    Sensor sensors[MAX_SENSORS];

    // Initialize all sensors to invalid state
    for (int i = 0; i < MAX_SENSORS; i++) {
        strcpy(sensors[i].name, "Invalid");
        sensors[i].temperature = -1;
    }

    // Prompt user for number of sensors
    printf("Enter number of sensors: ");
    scanf("%d", &numSensors);

    // Get sensor names and initialize valid sensors
    for (int i = 0; i < numSensors; i++) {
        printf("Enter sensor name %d: ", i + 1);
        scanf("%s", sensors[i].name);
        sensors[i].temperature = 0;
    }

    // Main loop
    while (1) {
        // Prompt user for action
        printf("\n");
        printf("1. Display temperatures\n");
        printf("2. Update temperature\n");
        printf("3. Exit\n");
        printf("Enter action: ");
        int action;
        scanf("%d", &action);

        // Perform action
        switch (action) {
        case 1:
            // Display temperatures
            printf("\n");
            for (int i = 0; i < numSensors; i++) {
                if (sensors[i].temperature >= 0) {
                    printf("%s: %.2f C\n", sensors[i].name, sensors[i].temperature);
                }
            }
            break;

        case 2:
            // Update temperature
            printf("\n");
            printf("Enter sensor name: ");
            char sensorName[MAX_SENSOR_NAME_LENGTH];
            scanf("%s", sensorName);

            int sensorIndex = -1;
            for (int i = 0; i < numSensors; i++) {
                if (strcmp(sensors[i].name, sensorName) == 0) {
                    sensorIndex = i;
                    break;
                }
            }

            if (sensorIndex >= 0) {
                printf("Enter new temperature for %s: ", sensorName);
                scanf("%lf", &sensors[sensorIndex].temperature);
            } else {
                printf("Sensor not found.\n");
            }
            break;

        case 3:
            // Exit
            exit(0);

        default:
            printf("Invalid action.\n");
        }
    }

    return 0;
}