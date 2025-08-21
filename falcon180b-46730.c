//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MIN_TEMP -273.15
#define MAX_TEMP 1000.0

// Function to convert Celsius to Fahrenheit
float celsius_to_fahrenheit(float celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

// Function to convert Fahrenheit to Celsius
float fahrenheit_to_celsius(float fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

// Function to read temperature from sensor
float read_temperature(void) {
    return 25.0; // Replace with your own code to read temperature from sensor
}

// Function to print temperature in Celsius and Fahrenheit
void print_temperature(float temperature) {
    printf("Current temperature: %.2f°C / %.2f°F\n", temperature, celsius_to_fahrenheit(temperature));
}

// Function to monitor temperature and log data
void temperature_monitor(float min_temp, float max_temp, float interval, FILE *log_file) {
    time_t start_time, end_time;
    double total_time;
    float current_temp, min_temp_celsius, max_temp_celsius;

    time(&start_time);
    min_temp_celsius = celsius_to_fahrenheit(min_temp);
    max_temp_celsius = celsius_to_fahrenheit(max_temp);

    while (TRUE) {
        current_temp = read_temperature();
        if (current_temp < min_temp_celsius || current_temp > max_temp_celsius) {
            fprintf(stderr, "Temperature out of range: %.2f°C\n", current_temp);
        }
        print_temperature(current_temp);
        fprintf(log_file, "%.2f,%.2f\n", current_temp, current_temp * 9.0 / 5.0 + 32.0);
        fflush(log_file);

        time(&end_time);
        total_time = difftime(end_time, start_time);
        if (total_time >= interval) {
            break;
        }
        usleep(100000); // Sleep for 100 milliseconds
    }
}

int main(int argc, char *argv[]) {
    float min_temp, max_temp, interval;
    FILE *log_file;

    // Parse command line arguments
    if (argc!= 5) {
        fprintf(stderr, "Usage: %s <min_temp> <max_temp> <interval> <log_file>\n", argv[0]);
        return 1;
    }

    min_temp = strtof(argv[1], NULL);
    max_temp = strtof(argv[2], NULL);
    interval = strtof(argv[3], NULL);

    log_file = fopen(argv[4], "w");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file: %s\n", argv[4]);
        return 1;
    }

    // Start temperature monitoring
    temperature_monitor(min_temp, max_temp, interval, log_file);

    fclose(log_file);
    return 0;
}