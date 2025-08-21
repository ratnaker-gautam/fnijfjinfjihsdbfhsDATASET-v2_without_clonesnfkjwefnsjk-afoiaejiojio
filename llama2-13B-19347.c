//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

typedef struct {
    char name[20];
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"meter", 1.0},
    {"kilometer", 1000.0},
    {"centimeter", 0.01},
    {" millimeter", 0.001},
    {"foot", 0.3048},
    {"yard", 0.9144},
    {"mile", 1609.344},
    {"inch", 0.0254},
    {"pound", 0.453592}
};

int main() {
    int i, j;
    char input[50];
    double output[MAX_CONVERSIONS];

    // prompt user for input
    printf("Enter a unit to convert: ");
    fgets(input, 50, stdin);

    // find the index of the input unit
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(input, units[i].name) == 0) {
            break;
        }
    }

    // if the input unit is not found, print an error message
    if (i == MAX_UNITS) {
        printf("Invalid unit. Please enter a valid unit to convert.\n");
        return 1;
    }

    // convert the input unit to all other units
    for (j = 0; j < MAX_CONVERSIONS; j++) {
        output[j] = units[i].value * units[j].value;
    }

    // print the conversion table
    for (j = 0; j < MAX_CONVERSIONS; j++) {
        printf("%s = %f %s\n", units[j].name, output[j], units[j].name);
    }

    return 0;
}