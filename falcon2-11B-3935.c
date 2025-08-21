//Falcon2-11B DATASET v1.0 Category: Unit converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Function to convert between different units
    float convert(float value, char* fromUnit, char* toUnit) {
        // Define conversion factors
        float factor_cm_to_m = 0.01;
        float factor_kg_to_g = 1000;
        float factor_cm_to_in = 0.393701;
        float factor_kg_to_lb = 2.20462;
        
        // Convert value to desired unit
        if (strcmp(fromUnit, "cm") == 0) {
            value *= factor_cm_to_m;
        } else if (strcmp(fromUnit, "kg") == 0) {
            value *= factor_kg_to_g;
        } else if (strcmp(fromUnit, "in") == 0) {
            value *= factor_cm_to_in;
        } else if (strcmp(fromUnit, "lb") == 0) {
            value *= factor_kg_to_lb;
        }
        
        // Convert value to desired unit
        if (strcmp(toUnit, "m") == 0) {
            value /= factor_cm_to_m;
        } else if (strcmp(toUnit, "g") == 0) {
            value /= factor_kg_to_g;
        } else if (strcmp(toUnit, "in") == 0) {
            value /= factor_cm_to_in;
        } else if (strcmp(toUnit, "lb") == 0) {
            value /= factor_kg_to_lb;
        }
        
        return value;
    }
    
    // Get user input
    float value;
    char fromUnit[20], toUnit[20];
    printf("Enter a value: ");
    scanf("%f", &value);
    printf("Enter the unit of the value (m/g/in/lb): ");
    scanf(" %s %s", fromUnit, toUnit);
    
    // Convert value to desired unit
    float convertedValue = convert(value, fromUnit, toUnit);
    
    // Display result
    printf("Converted value: %.2f %s\n", convertedValue, toUnit);
    
    return 0;
}