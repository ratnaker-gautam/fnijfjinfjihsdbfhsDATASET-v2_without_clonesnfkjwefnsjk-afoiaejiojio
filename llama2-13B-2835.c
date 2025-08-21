//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Declare a struct to store unit conversions
typedef struct {
    double value;  // value of the unit
    char symbol;  // symbol for the unit (e.g. 'm' for meters)
} Unit;

// Declare an array to store all possible unit conversions
Unit conversions[] = {
    {1, 'm'},    // meter
    {1000, 'km'},  // kilometer
    {1000000, 'cm'},  // centimeter
    {1000000000, 'mm'},  // millimeter
    {1, 's'},    // second
    {60, 'min'},  // minute
    {3600, 'h'},  // hour
    {86400, 'd'},  // day
    {1, 'kg'},    // kilogram
    {1000, 'g'},  // gram
    {1000000, 'kg'},  // megagram
    {1, '°C'},  // degree Celsius
    {100, '°F'}  // degree Fahrenheit
};

// Function to convert a value from one unit to another
double convert(double value, char from_unit, char to_unit) {
    // Find the index of the from unit and to unit in the conversions array
    int from_index = -1, to_index = -1;
    for (int i = 0; i < sizeof(conversions) / sizeof(conversions[0]); i++) {
        if (conversions[i].symbol == from_unit) {
            from_index = i;
        } else if (conversions[i].symbol == to_unit) {
            to_index = i;
        }
    }

    // Check if the conversion is valid
    if (from_index == -1 || to_index == -1) {
        printf("Invalid unit conversion request.\n");
        return 0;
    }

    // Calculate the conversion factor
    double factor = conversions[from_index].value / conversions[to_index].value;

    // Apply the conversion factor to the input value
    return value * factor;
}

int main() {
    double value = 5;  // input value
    char from_unit = 'm';  // meter
    char to_unit = 'km';  // kilometer

    // Perform the conversion
    double converted_value = convert(value, from_unit, to_unit);

    // Print the result
    printf("Value in %c is %f\n", to_unit, converted_value);

    return 0;
}