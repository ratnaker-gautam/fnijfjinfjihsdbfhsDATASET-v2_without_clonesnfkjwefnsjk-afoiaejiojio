//Falcon2-11B DATASET v1.0 Category: Unit converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Prompt user to enter the value to be converted
    printf("Enter the value to be converted: ");
    double value = atof(0); // Placeholder for user input

    // Prompt user to enter the unit to be converted from
    printf("Enter the unit to be converted from: ");
    char unitFrom[] = ""; // Placeholder for user input

    // Prompt user to enter the unit to be converted to
    printf("Enter the unit to be converted to: ");
    char unitTo[] = ""; // Placeholder for user input

    // Convert the value from the entered unit to the desired unit
    double convertedValue = 0.0; // Placeholder for converted value

    if (strcmp(unitFrom, "feet") == 0) {
        if (strcmp(unitTo, "inches") == 0) {
            convertedValue = value * 12;
        } else if (strcmp(unitTo, "centimeters") == 0) {
            convertedValue = value * 30.48;
        } else if (strcmp(unitTo, "meters") == 0) {
            convertedValue = value * 0.3048;
        }
    } else if (strcmp(unitFrom, "inches") == 0) {
        if (strcmp(unitTo, "feet") == 0) {
            convertedValue = value / 12;
        } else if (strcmp(unitTo, "centimeters") == 0) {
            convertedValue = value * 2.54;
        } else if (strcmp(unitTo, "meters") == 0) {
            convertedValue = value * 0.0254;
        }
    } else if (strcmp(unitFrom, "centimeters") == 0) {
        if (strcmp(unitTo, "feet") == 0) {
            convertedValue = value / 30.48;
        } else if (strcmp(unitTo, "inches") == 0) {
            convertedValue = value * 0.3937;
        } else if (strcmp(unitTo, "meters") == 0) {
            convertedValue = value * 0.01;
        }
    } else if (strcmp(unitFrom, "meters") == 0) {
        if (strcmp(unitTo, "feet") == 0) {
            convertedValue = value * 3.28084;
        } else if (strcmp(unitTo, "inches") == 0) {
            convertedValue = value * 39.3701;
        } else if (strcmp(unitTo, "centimeters") == 0) {
            convertedValue = value * 100.0;
        }
    }

    // Display the converted value
    printf("The converted value is: %.2f %s\n", convertedValue, unitTo);

    return 0;
}