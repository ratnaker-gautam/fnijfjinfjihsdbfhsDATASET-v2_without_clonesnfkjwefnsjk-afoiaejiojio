//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to convert Celsius to Fahrenheit
double celsiusToFahrenheit(double celsius) {
    double fahrenheit = (celsius * 1.8) + 32;
    return fahrenheit;
}

// Function to convert Fahrenheit to Celsius
double fahrenheitToCelsius(double fahrenheit) {
    double celsius = (fahrenheit - 32) / 1.8;
    return celsius;
}

// Function to read temperature from sensor
double readTemperature() {
    // Simulate reading from sensor
    double temperature = rand() % 100;
    return temperature;
}

int main() {
    double temperature = 0;
    double previousTemperature = 0;
    double minTemperature = 100;
    double maxTemperature = 0;
    double averageTemperature = 0;
    int count = 0;
    time_t startTime, endTime;
    double elapsedTime;

    srand(time(NULL));
    temperature = readTemperature();

    printf("Temperature Monitor\n");
    printf("--------------------\n");
    printf("Initial temperature: %.2f C\n", temperature);

    startTime = time(NULL);

    while (1) {
        usleep(1000000); // Sleep for 1 second

        // Read temperature from sensor
        temperature = readTemperature();

        // Convert Celsius to Fahrenheit
        double fahrenheit = celsiusToFahrenheit(temperature);

        // Update min and max temperatures
        if (temperature < minTemperature) {
            minTemperature = temperature;
        }
        if (temperature > maxTemperature) {
            maxTemperature = temperature;
        }

        // Calculate average temperature
        averageTemperature += temperature;
        count++;
        if (count == 10) {
            averageTemperature /= 10;
            count = 0;
        }

        // Print current temperature and statistics
        printf("\rCurrent temperature: %.2f C / %.2f F", temperature, fahrenheit);
        printf("\rMinimum temperature: %.2f C / %.2f F", minTemperature, celsiusToFahrenheit(minTemperature));
        printf("\rMaximum temperature: %.2f C / %.2f F", maxTemperature, celsiusToFahrenheit(maxTemperature));
        printf("\rAverage temperature: %.2f C", averageTemperature);

        // Check if program should exit
        if (temperature > 100) {
            printf("\nTemperature exceeded 100 C. Exiting program.\n");
            break;
        }
    }

    endTime = time(NULL);
    elapsedTime = difftime(endTime, startTime);

    printf("\nProgram terminated after %ld seconds.\n", elapsedTime);

    return 0;
}