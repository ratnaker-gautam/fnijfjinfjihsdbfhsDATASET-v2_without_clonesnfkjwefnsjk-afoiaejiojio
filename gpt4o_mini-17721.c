//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct Unit {
    char name[50];
    double value;
} Unit;

typedef struct Converter {
    Unit units[MAX_UNITS];
    int count;
} Converter;

// Function prototypes
void initialize_converter(Converter *converter);
void display_units(Converter *converter);
double convert_units(Converter *converter, double value, int from_unit, int to_unit);
void insert_unit(Converter *converter, char *name, double value);

int main() {
    Converter converter;
    initialize_converter(&converter);

    double input_value, output_value;
    int from_unit, to_unit;
    char from_unit_name[50], to_unit_name[50];

    printf("Welcome to the Neon Nexus Unit Converter.\n");
    printf("In this dystopian world, every byte counts.\n");
    
    while (1) {
        display_units(&converter);

        printf("Choose the unit you want to convert from (0 to %d): ", converter.count - 1);
        scanf("%d", &from_unit);
        
        if (from_unit < 0 || from_unit >= converter.count) {
            printf("Invalid unit selection. Try again.\n");
            continue;
        }

        printf("Choose the unit you want to convert to (0 to %d): ", converter.count - 1);
        scanf("%d", &to_unit);

        if (to_unit < 0 || to_unit >= converter.count) {
            printf("Invalid unit selection. Try again.\n");
            continue;
        }

        printf("Enter the value to convert from %s: ", converter.units[from_unit].name);
        scanf("%lf", &input_value);

        output_value = convert_units(&converter, input_value, from_unit, to_unit);
        printf("Converted value: %.4f %s\n", output_value, converter.units[to_unit].name);
        printf("=============================================\n");
    }

    return 0;
}

void initialize_converter(Converter *converter) {
    converter->count = 5;

    insert_unit(converter, "Neon Bytes", 1.0);          // Base unit
    insert_unit(converter, "Kilo Neon Bytes", 1024.0);
    insert_unit(converter, "Mega Neon Bytes", 1048576.0);
    insert_unit(converter, "Giga Neon Bytes", 1073741824.0);
    insert_unit(converter, "Tera Neon Bytes", 1099511627776.0);

    printf("Unit converter initialized with cyberpunk data streams.\n");
}

void display_units(Converter *converter) {
    printf("Available Units:\n");
    for (int i = 0; i < converter->count; i++) {
        printf("%d: %s\n", i, converter->units[i].name);
    }
}

double convert_units(Converter *converter, double value, int from_unit, int to_unit) {
    double base_value = value * converter->units[from_unit].value;
    return base_value / converter->units[to_unit].value;
}

void insert_unit(Converter *converter, char *name, double value) {
    if (converter->count < MAX_UNITS) {
        strcpy(converter->units[converter->count].name, name);
        converter->units[converter->count].value = value;
        converter->count++;
    } else {
        printf("Max unit limit reached. Cannot add more units.\n");
    }
}