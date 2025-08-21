//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function
#include <time.h>   // for time function

#define MAX_SENSORS 5        // Maximum number of temperature sensors
#define TEMP_HISTORY 10      // Number of readings to keep track of

// Structure for a temperature sensor
typedef struct {
    int id;                                  // Sensor ID
    float current_temp;                      // Current temperature
    float temp_history[TEMP_HISTORY];        // History of temperature readings
    int history_index;                       // Current index for history
} TempSensor;

// Function prototypes
void initialize_sensors(TempSensor sensors[], int count);
void update_temperature(TempSensor* sensor);
void record_temperature(TempSensor* sensor);
float calculate_average(TempSensor* sensor);
void display_sensor_data(TempSensor sensors[], int count);
void simulate_sensor_activity(TempSensor sensors[], int count);

int main() {
    TempSensor sensors[MAX_SENSORS];
    int running = 1;
    
    printf("=== Welcome to the Retro Temperature Monitor ===\n");
    printf("Initializing sensors...\n");
    initialize_sensors(sensors, MAX_SENSORS);

    while (running) {
        simulate_sensor_activity(sensors, MAX_SENSORS);
        display_sensor_data(sensors, MAX_SENSORS);
        sleep(3); // Wait for a few seconds before updating
    }

    return 0; // Exit the program
}

void initialize_sensors(TempSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;
        sensors[i].current_temp = 0.0;
        sensors[i].history_index = 0;
        for (int j = 0; j < TEMP_HISTORY; j++) {
            sensors[i].temp_history[j] = 0.0;
        }
    }
}

void update_temperature(TempSensor* sensor) {
    // Simulating getting a temperature from a sensor within a range
    sensor->current_temp = (rand() % 401 - 200) / 10.0; // Random temperature between -20.0 to 20.0
}

void record_temperature(TempSensor* sensor) {
    sensor->temp_history[sensor->history_index] = sensor->current_temp;
    sensor->history_index = (sensor->history_index + 1) % TEMP_HISTORY;
}

float calculate_average(TempSensor* sensor) {
    float sum = 0.0;
    for (int i = 0; i < TEMP_HISTORY; i++) {
        sum += sensor->temp_history[i];
    }
    return sum / TEMP_HISTORY;
}

void display_sensor_data(TempSensor sensors[], int count) {
    printf("\n--- Sensor Data ---\n");
    for (int i = 0; i < count; i++) {
        printf("Sensor ID: %d\n", sensors[i].id);
        printf("Current Temperature: %.2f °C\n", sensors[i].current_temp);
        printf("Temperature History: ");
        for (int j = 0; j < TEMP_HISTORY; j++) {
            printf("%.2f ", sensors[i].temp_history[j]);
        }
        printf("\nAverage Temperature: %.2f °C\n\n", calculate_average(&sensors[i]));
    }
}

void simulate_sensor_activity(TempSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        update_temperature(&sensors[i]);
        record_temperature(&sensors[i]);
    }
}