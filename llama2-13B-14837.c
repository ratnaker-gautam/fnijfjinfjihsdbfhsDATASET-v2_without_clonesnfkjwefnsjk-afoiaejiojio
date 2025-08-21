//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_LENGTH 20
#define MAX_WEIGHT 50
#define MAX_TEMP 100

// Structure to store unit conversions
typedef struct {
    char *name; // Unit name (e.g. "cm", "m", "kg", "g", "°C", "°F")
    double factor; // Conversion factor (e.g. 100 for cm to m)
} UnitConversion;

// Array to store unit conversions
UnitConversion conversions[MAX_UNITS] = {
    {"cm", 100}, // Centimeters to meters
    {"m", 1}, // Meters to centimeters
    {"kg", 1000}, // Kilograms to grams
    {"g", 0.01}, // Grams to kilograms
    {"°C", 1.8}, // Celsius to Fahrenheit
    {"°F", 180/((double)273.15)} // Fahrenheit to Celsius
};

// Function to convert a value from one unit to another
double convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(from_unit, conversions[i].name) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    return value * conversions[i].factor / conversions[i].factor;
}

int main() {
    double length = 10.5; // Length in centimeters
    double weight = 2.5; // Weight in grams
    double temperature = 20; // Temperature in Celsius

    // Convert length from centimeters to meters
    length = convert(length, "cm", "m");
    printf("Length in meters: %f\n", length);

    // Convert weight from grams to kilograms
    weight = convert(weight, "g", "kg");
    printf("Weight in kilograms: %f\n", weight);

    // Convert temperature from Celsius to Fahrenheit
    temperature = convert(temperature, "°C", "°F");
    printf("Temperature in Fahrenheit: %f\n", temperature);

    return 0;
}