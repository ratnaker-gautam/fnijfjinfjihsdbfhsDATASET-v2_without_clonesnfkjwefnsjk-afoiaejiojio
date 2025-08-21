//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONVERSIONS 10
#define MAX_LENGTH 50

typedef struct {
    char unit_name[MAX_LENGTH];
    double conversion_factor; // To meters by default
} Unit;

typedef struct {
    Unit units[MAX_CONVERSIONS];
    int count;
} UnitConverter;

// Function prototypes
void initialize_units(UnitConverter *converter);
int add_unit(UnitConverter *converter, const char *unit_name, double factor);
void display_units(const UnitConverter *converter);
double convert_length(const UnitConverter *converter, double value, const char *from_unit, const char *to_unit);

int main() {
    UnitConverter converter;
    initialize_units(&converter);

    double value;
    char from_unit[MAX_LENGTH], to_unit[MAX_LENGTH];

    while (1) {
        printf("\nLength Unit Converter\n");
        display_units(&converter);
        
        printf("Enter value to convert (or type 'exit' to quit): ");
        char input[MAX_LENGTH];
        fgets(input, sizeof(input), stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
        
        value = atof(input);

        printf("Convert from unit: ");
        fgets(from_unit, sizeof(from_unit), stdin);
        from_unit[strcspn(from_unit, "\n")] = 0; // Remove newline character

        printf("Convert to unit: ");
        fgets(to_unit, sizeof(to_unit), stdin);
        to_unit[strcspn(to_unit, "\n")] = 0; // Remove newline character

        double result = convert_length(&converter, value, from_unit, to_unit);
        if (result == -1) {
            printf("Invalid units provided. Please try again.\n");
        } else {
            printf("Converted value: %.2f %s\n", result, to_unit);
        }
    }
    return 0;
}

void initialize_units(UnitConverter *converter) {
    converter->count = 0;
    add_unit(converter, "meters", 1.0);
    add_unit(converter, "kilometers", 1000.0);
    add_unit(converter, "centimeters", 0.01);
    add_unit(converter, "millimeters", 0.001);
    add_unit(converter, "miles", 1609.34);
    add_unit(converter, "yards", 0.9144);
    add_unit(converter, "feet", 0.3048);
    add_unit(converter, "inches", 0.0254);
    add_unit(converter, "nautical miles", 1852.0);
}

int add_unit(UnitConverter *converter, const char *unit_name, double factor) {
    if (converter->count < MAX_CONVERSIONS) {
        strncpy(converter->units[converter->count].unit_name, unit_name, MAX_LENGTH);
        converter->units[converter->count].conversion_factor = factor;
        converter->count++;
        return 0; // Success
    }
    return -1; // Failure
}

void display_units(const UnitConverter *converter) {
    printf("Available units for conversion:\n");
    for (int i = 0; i < converter->count; i++) {
        printf(" - %s\n", converter->units[i].unit_name);
    }
}

double convert_length(const UnitConverter *converter, double value, const char *from_unit, const char *to_unit) {
    double from_factor = -1, to_factor = -1;

    for (int i = 0; i < converter->count; i++) {
        if (strcmp(converter->units[i].unit_name, from_unit) == 0) {
            from_factor = converter->units[i].conversion_factor;
        }
        if (strcmp(converter->units[i].unit_name, to_unit) == 0) {
            to_factor = converter->units[i].conversion_factor;
        }
    }

    if (from_factor == -1 || to_factor == -1) {
        return -1; // Invalid units
    }

    // Convert from 'from_unit' to meters, then to 'to_unit'
    return value * (from_factor / to_factor);
}