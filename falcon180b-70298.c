//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ephemeral
#include <stdio.h>

// Define a struct to hold temperature data
typedef struct {
    float temperature;
    char *location;
} Temperature;

// Define a function to print temperature data
void print_temperature(Temperature temp) {
    printf("Temperature: %.2f %s\n", temp.temperature, temp.location);
}

// Define a function to read temperature data from a file
Temperature read_temperature_file(char *filename) {
    FILE *fp;
    Temperature temp;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    fscanf(fp, "%s %.2f", temp.location, &temp.temperature);

    fclose(fp);

    return temp;
}

// Define a function to get the current temperature from a sensor
Temperature get_current_temperature() {
    Temperature temp;

    temp.temperature = 25.0; // Replace with code to read temperature from sensor
    temp.location = "Room 1";

    return temp;
}

// Define a function to monitor temperature changes
void monitor_temperature(Temperature current_temp, Temperature previous_temp, float threshold) {
    if (current_temp.temperature > previous_temp.temperature + threshold) {
        printf("Temperature warning: %s\n", current_temp.location);
    }
}

int main() {
    Temperature current_temp, previous_temp;
    float threshold = 2.0;

    previous_temp = read_temperature_file("previous_temp.txt");
    current_temp = get_current_temperature();

    print_temperature(current_temp);
    monitor_temperature(current_temp, previous_temp, threshold);

    return 0;
}