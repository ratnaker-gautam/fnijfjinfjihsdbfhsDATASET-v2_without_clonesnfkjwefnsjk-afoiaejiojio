//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Define the unit conversion functions
double convert_length(double value, char from_unit, char to_unit) {
    if (from_unit == 'm' && to_unit == 'cm') {
        return value * 100;
    } else if (from_unit == 'cm' && to_unit == 'm') {
        return value / 100;
    } else if (from_unit == 'km' && to_unit == 'm') {
        return value * 1000;
    } else if (from_unit == 'm' && to_unit == 'km') {
        return value / 1000;
    } else if (from_unit == 'in' && to_unit == 'cm') {
        return value * 2.54;
    } else if (from_unit == 'cm' && to_unit == 'in') {
        return value / 2.54;
    } else if (from_unit == 'ft' && to_unit == 'm') {
        return value * 0.3048;
    } else if (from_unit == 'm' && to_unit == 'ft') {
        return value / 0.3048;
    } else {
        printf("Invalid unit conversion specified.\n");
        return 0;
    }
}

double convert_mass(double value, char from_unit, char to_unit) {
    if (from_unit == 'g' && to_unit == 'kg') {
        return value / 1000;
    } else if (from_unit == 'kg' && to_unit == 'g') {
        return value * 1000;
    } else if (from_unit == 'lb' && to_unit == 'kg') {
        return value * 0.453592;
    } else if (from_unit == 'kg' && to_unit == 'lb') {
        return value / 0.453592;
    } else {
        printf("Invalid unit conversion specified.\n");
        return 0;
    }
}

double convert_temperature(double value, char from_unit, char to_unit) {
    if (from_unit == 'c' && to_unit == 'f') {
        return (value * 9 / 5) + 32;
    } else if (from_unit == 'f' && to_unit == 'c') {
        return (value - 32) * 5 / 9;
    } else {
        printf("Invalid unit conversion specified.\n");
        return 0;
    }
}

// Define the main function
int main() {
    // Get the input from the user
    double value;
    char from_unit, to_unit;
    printf("Enter the value to be converted: ");
    scanf("%lf", &value);
    printf("Enter the unit to convert from (e.g., m, cm, kg, g, c, f): ");
    scanf(" %c", &from_unit);
    printf("Enter the unit to convert to (e.g., m, cm, kg, g, c, f): ");
    scanf(" %c", &to_unit);

    // Convert the value using the appropriate function
    double converted_value;
    if (from_unit == 'm' || from_unit == 'cm' || from_unit == 'km' || from_unit == 'in' ||
        from_unit == 'ft') {
        converted_value = convert_length(value, from_unit, to_unit);
    } else if (from_unit == 'g' || from_unit == 'kg' || from_unit == 'lb') {
        converted_value = convert_mass(value, from_unit, to_unit);
    } else if (from_unit == 'c' || from_unit == 'f') {
        converted_value = convert_temperature(value, from_unit, to_unit);
    } else {
        printf("Invalid unit specified.\n");
        return 1;
    }

    // Print the result
    printf("The converted value is: %lf %c\n", converted_value, to_unit);

    return 0;
}