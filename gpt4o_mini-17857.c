//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double conversion_factor;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int count;
} UnitSystem;

void add_unit(UnitSystem *system, const char *name, double conversion_factor) {
    if (system->count < MAX_UNITS) {
        strncpy(system->units[system->count].name, name, MAX_NAME_LENGTH);
        system->units[system->count].conversion_factor = conversion_factor;
        system->count++;
    } else {
        printf("Maximum number of units reached.\n");
    }
}

void display_units(UnitSystem *system) {
    printf("Available Units:\n");
    for (int i = 0; i < system->count; i++) {
        printf("%d. %s (Conversion Factor: %.6f)\n", i + 1, system->units[i].name, system->units[i].conversion_factor);
    }
}

double convert(double value, double from_factor, double to_factor) {
    return (value / from_factor) * to_factor;
}

void perform_conversion(UnitSystem *system) {
    int from_index, to_index;
    double value;

    display_units(system);
    printf("Select unit to convert from (1 to %d): ", system->count);
    scanf("%d", &from_index);
    from_index--; // Adjust for zero-based index

    printf("Select unit to convert to (1 to %d): ", system->count);
    scanf("%d", &to_index);
    to_index--; // Adjust for zero-based index

    printf("Enter the value to convert: ");
    scanf("%lf", &value);

    if (from_index >= 0 && from_index < system->count && to_index >= 0 && to_index < system->count) {
        double converted_value = convert(value, system->units[from_index].conversion_factor, system->units[to_index].conversion_factor);
        printf("%.2f %s is %.2f %s\n", value, system->units[from_index].name, converted_value, system->units[to_index].name);
    } else {
        printf("Invalid unit selection.\n");
    }
}

void initialize_units(UnitSystem *system) {
    system->count = 0;
    add_unit(system, "Feet", 0.3048);       // 1 foot = 0.3048 meters
    add_unit(system, "Meters", 1.0);          // Base unit
    add_unit(system, "Kilometers", 1000.0);   // 1 km = 1000 meters
    add_unit(system, "Inches", 0.0254);       // 1 inch = 0.0254 meters
    add_unit(system, "Yards", 0.9144);         // 1 yard = 0.9144 meters
    add_unit(system, "Miles", 1609.34);        // 1 mile = 1609.34 meters
    add_unit(system, "Centimeters", 0.01);    // 1 cm = 0.01 meters
}

int main() {
    UnitSystem length_units;
    initialize_units(&length_units);

    int continue_conversion = 1;
    while (continue_conversion) {
        perform_conversion(&length_units);
        printf("Do you want to perform another conversion? (1 for Yes, 0 for No): ");
        scanf("%d", &continue_conversion);
    }

    printf("Thank you for using the Unit Converter!\n");
    return 0;
}