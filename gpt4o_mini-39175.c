//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SENSORS 5

typedef struct {
    float temperature;
    char location[50];
} Sensor;

void initializeSensors(Sensor sensors[]) {
    const char* locations[NUM_SENSORS] = {
        "Living Room",
        "Bedroom",
        "Kitchen",
        "Bathroom",
        "Garage"
    };
    
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].temperature = (rand() % 401) / 10.0 - 20.0; // Random temp between -20 to 20
        strncpy(sensors[i].location, locations[i], sizeof(sensors[i].location));
    }
}

void displaySensorData(Sensor sensors[]) {
    printf("\nTemperature Sensor Readings:\n");
    printf("--------------------------------------\n");
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("Sensor Location: %s | Temperature: %.1f °C\n", sensors[i].location, sensors[i].temperature);
    }
}

float calculateAverageTemperature(Sensor sensors[]) {
    float total = 0.0;
    for (int i = 0; i < NUM_SENSORS; i++) {
        total += sensors[i].temperature;
    }
    return total / NUM_SENSORS;
}

float findMinTemperature(Sensor sensors[]) {
    float minTemp = sensors[0].temperature;
    for (int i = 1; i < NUM_SENSORS; i++) {
        if (sensors[i].temperature < minTemp) {
            minTemp = sensors[i].temperature;
        }
    }
    return minTemp;
}

float findMaxTemperature(Sensor sensors[]) {
    float maxTemp = sensors[0].temperature;
    for (int i = 1; i < NUM_SENSORS; i++) {
        if (sensors[i].temperature > maxTemp) {
            maxTemp = sensors[i].temperature;
        }
    }
    return maxTemp;
}

void updateSensorReading(Sensor* sensor) {
    printf("Updating sensor for location '%s'. Current temperature: %.1f °C\n", sensor->location, sensor->temperature);
    printf("Please enter new temperature for %s: ", sensor->location);
    scanf("%f", &sensor->temperature);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Sensor sensors[NUM_SENSORS];

    initializeSensors(sensors);
    
    char choice;
    do {
        displaySensorData(sensors);
        
        float average = calculateAverageTemperature(sensors);
        float minTemp = findMinTemperature(sensors);
        float maxTemp = findMaxTemperature(sensors);

        printf("\nAverage Temperature: %.1f °C", average);
        printf("\nMinimum Temperature: %.1f °C", minTemp);
        printf("\nMaximum Temperature: %.1f °C\n", maxTemp);

        printf("\nDo you want to update a sensor reading? (y/n): ");
        scanf(" %c", &choice);
        
        if (choice == 'y') {
            int sensorIndex;
            printf("Select sensor to update (0-%d): ", NUM_SENSORS - 1);
            scanf("%d", &sensorIndex);
            
            if (sensorIndex >= 0 && sensorIndex < NUM_SENSORS) {
                updateSensorReading(&sensors[sensorIndex]);
            } else {
                printf("Invalid sensor index!\n");
            }
        }

    } while (choice == 'y');

    printf("Exiting temperature monitor. Goodbye!\n");
    return 0;
}