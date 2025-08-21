//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TRUE 1
#define FALSE 0

// Function to read temperature from sensor
float read_temperature() {
    float temperature = 0.0;
    FILE *fp;
    char line[100];
    fp = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
    if (fp == NULL) {
        printf("Error reading temperature\n");
        exit(1);
    }
    fgets(line, sizeof(line), fp);
    fclose(fp);
    temperature = atof(line);
    return temperature;
}

// Function to print temperature in a formatted way
void print_temperature(float temperature) {
    printf("Current temperature: %.2f°C\n", temperature);
}

// Function to set fan speed based on temperature
void set_fan_speed(float temperature) {
    if (temperature < 40.0) {
        system("echo 0 > /sys/class/thermal/thermal_zone0/trip_point_0_temp");
        system("echo 0 > /sys/class/thermal/thermal_zone0/trip_point_1_temp");
    } else if (temperature >= 40.0 && temperature < 60.0) {
        system("echo 40000 > /sys/class/thermal/thermal_zone0/trip_point_0_temp");
        system("echo 50000 > /sys/class/thermal/thermal_zone0/trip_point_1_temp");
    } else {
        system("echo 60000 > /sys/class/thermal/thermal_zone0/trip_point_0_temp");
        system("echo 70000 > /sys/class/thermal/thermal_zone0/trip_point_1_temp");
    }
}

// Function to monitor temperature continuously
void monitor_temperature() {
    float temperature = 0.0;
    while (TRUE) {
        temperature = read_temperature();
        print_temperature(temperature);
        set_fan_speed(temperature);
        sleep(5);
    }
}

int main() {
    monitor_temperature();
    return 0;
}