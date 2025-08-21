//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define LOG_SIZE 100

typedef struct {
    int id;
    float temperature;
} Sensor;

typedef struct {
    int sensor_id;
    float temperature;
    time_t timestamp;
} TemperatureLog;

Sensor sensors[MAX_SENSORS];
TemperatureLog logs[LOG_SIZE];
int log_index = 0;

void initialize_sensors() {
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = (rand() % 1000) / 10.0;  // Random temperature between 0.0 and 100.0
    }
}

float read_sensor_temperature(int sensor_id) {
    if (sensor_id < 1 || sensor_id > MAX_SENSORS) {
        fprintf(stderr, "Error: Invalid sensor ID.\n");
        return -1;
    }
    return sensors[sensor_id - 1].temperature;
}

void log_temperature(int sensor_id, float temperature) {
    if (log_index >= LOG_SIZE) {
        fprintf(stderr, "Log size exceeded. Please clear the logs.\n");
        return;
    }
    logs[log_index].sensor_id = sensor_id;
    logs[log_index].temperature = temperature;
    logs[log_index].timestamp = time(NULL);
    log_index++;
}

void display_temperature_logs() {
    printf("\n--- Temperature Logs ---\n");
    for (int i = 0; i < log_index; i++) {
        struct tm *tm_info = localtime(&logs[i].timestamp);
        char buffer[26];
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("Sensor ID: %d, Temp: %.2f°C, Time: %s\n",
               logs[i].sensor_id, logs[i].temperature, buffer);
    }
    printf("------------------------\n");
}

void clear_temperature_logs() {
    log_index = 0;
    printf("Logs cleared.\n");
}

void display_sensor_status() {
    printf("\n--- Sensor Status ---\n");
    for (int i = 0; i < MAX_SENSORS; i++) {
        printf("Sensor ID: %d, Temperature: %.2f°C\n", sensors[i].id, sensors[i].temperature);
    }
    printf("---------------------\n");
}

int main() {
    srand(time(NULL));
    initialize_sensors();

    int choice;
    do {
        printf("\nTemperature Monitoring System\n");
        printf("1. Display Sensor Status\n");
        printf("2. Read Temperature\n");
        printf("3. Log Temperature\n");
        printf("4. Display Temperature Logs\n");
        printf("5. Clear Temperature Logs\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_sensor_status();
                break;
            case 2: {
                int sensor_id;
                printf("Enter Sensor ID (1 to %d): ", MAX_SENSORS);
                scanf("%d", &sensor_id);
                float temperature = read_sensor_temperature(sensor_id);
                if (temperature >= 0) {
                    printf("Current Temperature of Sensor %d: %.2f°C\n", sensor_id, temperature);
                }
                break;
            }
            case 3: {
                int sensor_id;
                printf("Enter Sensor ID to log (1 to %d): ", MAX_SENSORS);
                scanf("%d", &sensor_id);
                float temperature = read_sensor_temperature(sensor_id);
                if (temperature >= 0) {
                    log_temperature(sensor_id, temperature);
                    printf("Logged Temperature: %.2f°C for Sensor %d\n", temperature, sensor_id);
                }
                break;
            }
            case 4:
                display_temperature_logs();
                break;
            case 5:
                clear_temperature_logs();
                break;
            case 6:
                printf("Exiting the program. Thank you.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}