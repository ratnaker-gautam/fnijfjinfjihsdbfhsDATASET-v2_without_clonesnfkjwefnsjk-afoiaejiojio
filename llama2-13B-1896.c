//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5
#define MAX_INPUT_LENGTH 20

// Structure to store unit information
typedef struct {
    char *name;
    double conversion_factor;
} unit_t;

// Array to store all available units
unit_t units[MAX_UNITS] = {
    {"m", 1.0}, // meter
    {"cm", 0.01}, // centimeter
    {"mm", 0.001}, // millimeter
    {"km", 1000.0}, // kilometer
    {"mi", 1609.344} // mile
};

// Function to get user input
char *get_input(void) {
    char input[MAX_INPUT_LENGTH];
    printf("Enter a length: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    return input;
}

// Function to convert a length from one unit to another
double convert_length(double length, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit %s\n", from_unit);
        return 0;
    }
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit %s\n", to_unit);
        return 0;
    }
    return length * units[i].conversion_factor / units[i - 1].conversion_factor;
}

int main(void) {
    char *input = get_input();
    double length = strtod(input, NULL);
    char *from_unit = "m";
    char *to_unit = "cm";
    double converted_length = convert_length(length, from_unit, to_unit);
    printf("The length in %s is %f\n", to_unit, converted_length);
    return 0;
}