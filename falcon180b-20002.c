//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LEN 50
#define MAX_SENSOR_DATA_LEN 100

// Sensor data structure
typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    char data[MAX_SENSOR_DATA_LEN];
} sensor_data_t;

// Function to read sensor data from a file
void read_sensor_data(FILE *file, sensor_data_t *sensors) {
    int i = 0;
    char line[MAX_SENSOR_DATA_LEN];
    while (fgets(line, MAX_SENSOR_DATA_LEN, file)) {
        if (i >= MAX_SENSORS) {
            printf("Error: Maximum number of sensors exceeded.\n");
            exit(1);
        }
        strcpy(sensors[i].name, line);
        i++;
    }
}

// Function to print sensor data
void print_sensor_data(sensor_data_t *sensors) {
    int i = 0;
    while (i < MAX_SENSORS && sensors[i].name[0]!= '\0') {
        printf("Sensor %d: %s\n", i+1, sensors[i].name);
        printf("Data: %s\n\n", sensors[i].data);
        i++;
    }
}

// Function to calculate average temperature from sensor data
double calculate_average_temperature(sensor_data_t *sensors) {
    int i = 0;
    double sum = 0.0;
    while (i < MAX_SENSORS && sensors[i].name[0]!= '\0') {
        char *data_str = strtok(sensors[i].data, " ");
        double data = atof(data_str);
        sum += data;
        i++;
    }
    return sum / (MAX_SENSORS - 1);
}

int main() {
    FILE *file;
    char filename[50] = "sensor_data.txt";
    sensor_data_t sensors[MAX_SENSORS];

    // Open the sensor data file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open sensor data file.\n");
        exit(1);
    }

    // Read sensor data from the file
    read_sensor_data(file, sensors);

    // Print sensor data
    printf("Sensor Data:\n");
    print_sensor_data(sensors);

    // Calculate average temperature
    double avg_temp = calculate_average_temperature(sensors);
    printf("Average Temperature: %.2f C\n", avg_temp);

    // Close the sensor data file
    fclose(file);

    return 0;
}