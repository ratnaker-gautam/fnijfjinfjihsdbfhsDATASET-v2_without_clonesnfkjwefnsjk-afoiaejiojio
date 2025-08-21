//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 5
#define MAX_VALUE 1000000000

// Structure to hold unit information
typedef struct {
    char *name;
    double factor;
} unit_t;

// Array to store unit information
unit_t units[MAX_UNITS] = {
    {"", 1.0},
    {"m", 0.01},
    {"cm", 0.001},
    {"mm", 0.0001},
    {"km", 1000}
};

// Function to convert a value from one unit to another
double convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            break;
        }
    }
    
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            break;
        }
    }
    
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", to_unit);
        return 0;
    }
    
    return value * units[i].factor;
}

int main() {
    double value = 50;
    char from_unit[] = "m";
    char to_unit[] = "km";
    
    printf("Value in meter: %f\n", value);
    value = convert(value, from_unit, to_unit);
    printf("Value in kilometer: %f\n", value);
    
    return 0;
}