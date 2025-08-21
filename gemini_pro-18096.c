//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the conversion factors
#define METERS_TO_FEET 3.28084
#define FEET_TO_METERS 0.3048
#define POUNDS_TO_KILOGRAMS 0.453592
#define KILOGRAMS_TO_POUNDS 2.20462

// Define the unit types
enum unit_type {
    METERS,
    FEET,
    POUNDS,
    KILOGRAMS
};

// Define the conversion function
double convert(double value, enum unit_type from_unit, enum unit_type to_unit) {
    switch (from_unit) {
        case METERS:
            if (to_unit == FEET) {
                return value * METERS_TO_FEET;
            } else if (to_unit == KILOGRAMS) {
                return value * 0.001;
            } else {
                return value;
            }
        case FEET:
            if (to_unit == METERS) {
                return value * FEET_TO_METERS;
            } else if (to_unit == KILOGRAMS) {
                return value * 0.00220462;
            } else {
                return value;
            }
        case POUNDS:
            if (to_unit == KILOGRAMS) {
                return value * POUNDS_TO_KILOGRAMS;
            } else {
                return value;
            }
        case KILOGRAMS:
            if (to_unit == POUNDS) {
                return value * KILOGRAMS_TO_POUNDS;
            } else if (to_unit == METERS) {
                return value * 1000;
            } else {
                return value;
            }
        default:
            return 0;
    }
}

// Define the main function
int main() {
    // Get the input value and unit type
    double value;
    char unit;
    printf("Enter the value: ");
    scanf("%lf", &value);
    printf("Enter the unit (m, f, p, or kg): ");
    scanf(" %c", &unit);

    // Convert the value to the desired unit
    enum unit_type from_unit;
    switch (unit) {
        case 'm':
            from_unit = METERS;
            break;
        case 'f':
            from_unit = FEET;
            break;
        case 'p':
            from_unit = POUNDS;
            break;
        case 'kg':
            from_unit = KILOGRAMS;
            break;
        default:
            printf("Invalid unit\n");
            return 1;
    }

    // Get the desired unit type
    enum unit_type to_unit;
    printf("Enter the desired unit (m, f, p, or kg): ");
    scanf(" %c", &unit);
    switch (unit) {
        case 'm':
            to_unit = METERS;
            break;
        case 'f':
            to_unit = FEET;
            break;
        case 'p':
            to_unit = POUNDS;
            break;
        case 'kg':
            to_unit = KILOGRAMS;
            break;
        default:
            printf("Invalid unit\n");
            return 1;
    }

    // Convert the value
    double converted_value = convert(value, from_unit, to_unit);

    // Print the converted value
    printf("The converted value is: %lf %c\n", converted_value, unit);

    return 0;
}