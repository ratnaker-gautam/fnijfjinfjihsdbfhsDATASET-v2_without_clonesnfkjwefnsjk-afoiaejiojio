//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_COUNT 10

typedef struct {
    char name[20];
    double factor;
} unit_t;

unit_t units[UNIT_COUNT] = {
    {"inch", 2.54},
    {"foot", 12},
    {"yard", 36},
    {"mile", 5280},
    {"pound", 0.453592},
    {"ounce", 0.0283495},
    {"temperature", 0.0625},
    {"celsius", 0.01},
    {"fahrenheit", 1.8}
};

void print_units(void) {
    printf("Available units:\n");
    for (int i = 0; i < UNIT_COUNT; i++) {
        printf("  %s (%f)\n", units[i].name, units[i].factor);
    }
}

double convert(double value, char* from_unit, char* to_unit) {
    for (int i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            value *= units[i].factor;
            break;
        }
    }
    for (int i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            value /= units[i].factor;
            break;
        }
    }
    return value;
}

int main(void) {
    print_units();

    double length = 5;  // inches
    double weight = 10; // pounds
    double temperature = 20; // celsius

    length = convert(length, "inch", "foot");
    weight = convert(weight, "pound", "ounce");
    temperature = convert(temperature, "celsius", "fahrenheit");

    printf("Length in feet: %f\n", length);
    printf("Weight in ounces: %f\n", weight);
    printf("Temperature in fahrenheit: %f\n", temperature);

    return 0;
}