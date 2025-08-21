//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to convert Celsius to Fahrenheit
double celsiusToFahrenheit(double celsius) {
    return (celsius * 9/5) + 32;
}

// Function to convert Fahrenheit to Celsius
double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32) * 5/9;
}

// Function to get current date and time
void getDateTime(char* dateTime) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(dateTime, 80, "%Y-%m-%d %H:%M:%S", t);
}

// Function to get current temperature in Celsius
double getCurrentTemperature() {
    FILE* file = fopen("temperature.txt", "r");
    char line[80];
    double temperature = 0;
    if (file!= NULL) {
        fgets(line, 80, file);
        sscanf(line, "%lf", &temperature);
        fclose(file);
    }
    return temperature;
}

// Function to display temperature in both Celsius and Fahrenheit
void displayTemperature(double temperature) {
    printf("Current temperature: %.2lf C / %.2lf F\n", temperature, celsiusToFahrenheit(temperature));
}

// Function to log temperature data to file
void logTemperature(double temperature) {
    time_t now = time(NULL);
    char dateTime[80];
    getDateTime(dateTime);
    FILE* file = fopen("temperature.txt", "a");
    fprintf(file, "%s - %.2lf C\n", dateTime, temperature);
    fclose(file);
}

int main() {
    srand(time(NULL));
    double temperature = rand() % 41 - 20; // Generate random temperature between -20 and 40 degrees Celsius
    displayTemperature(temperature);
    logTemperature(temperature);
    return 0;
}