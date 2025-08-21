//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define BUFFER_SIZE 256

typedef struct {
    int id;
    float temperature;
    time_t timestamp;
} SensorData;

void read_sensor(SensorData *sensor);
void log_temperature(SensorData *sensor);
void display_temperature(SensorData *sensor);
void check_threshold(SensorData *sensor);
void simulate_sensor_failure();

int main() {
    SensorData sensors[MAX_SENSORS];
    int i;

    // Initialize sensors
    for (i = 0; i < MAX_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
        sensors[i].timestamp = time(NULL);
    }

    // Main monitoring loop
    while (1) {
        printf("\n***** Temperature Monitoring System *****\n");
        for (i = 0; i < MAX_SENSORS; i++) {
            read_sensor(&sensors[i]);
            display_temperature(&sensors[i]);
            log_temperature(&sensors[i]);
            check_threshold(&sensors[i]);
        }
        simulate_sensor_failure();
        sleep(5); // Delay between readings
    }

    return 0;
}

void read_sensor(SensorData *sensor) {
    // Simulate reading temperature from a sensor
    sensor->temperature = (float)(rand() % 100) + ((float)(rand() % 100) / 100); // random temperature between 0.00 - 100.00
    sensor->timestamp = time(NULL);
}

void log_temperature(SensorData *sensor) {
    FILE *log_file;
    log_file = fopen("temperature_log.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Sensor %d: Temperature: %.2f °C, Timestamp: %s",
                sensor->id, sensor->temperature, ctime(&sensor->timestamp));
        fclose(log_file);
    } else {
        perror("Error opening log file");
    }
}

void display_temperature(SensorData *sensor) {
    printf("Sensor %d - Temperature: %.2f °C at %s",
           sensor->id, sensor->temperature, ctime(&sensor->timestamp));
}

void check_threshold(SensorData *sensor) {
    const float upper_limit = 75.0; // threshold for warning
    const float lower_limit = 5.0; // threshold for warning

    if (sensor->temperature >= upper_limit) {
        printf("Warning: Sensor %d temperature is too high!\n", sensor->id);
    } else if (sensor->temperature <= lower_limit) {
        printf("Warning: Sensor %d temperature is too low!\n", sensor->id);
    }
}

void simulate_sensor_failure() {
   static int fail_count = 0;
   fail_count++;
   
   if (fail_count % 10 == 0) {
       printf("Warning: Sensor failure detected! Check connections.\n");
   }
}