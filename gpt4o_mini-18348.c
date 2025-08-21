//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONVERSIONS 100

typedef struct {
    char name[20];
    double factor;
} Unit;

typedef struct {
    Unit units[MAX_CONVERSIONS];
    int count;
} UnitConverter;

void initUnitConverter(UnitConverter *converter) {
    converter->count = 0;
}

void addUnit(UnitConverter *converter, const char *name, double factor) {
    if (converter->count < MAX_CONVERSIONS) {
        strncpy(converter->units[converter->count].name, name, sizeof(converter->units[converter->count].name) - 1);
        converter->units[converter->count].name[sizeof(converter->units[converter->count].name) - 1] = '\0'; // null-terminate
        converter->units[converter->count].factor = factor;
        converter->count++;
    } else {
        printf("Maximum number of conversions reached!\n");
    }
}

void displayUnits(UnitConverter *converter) {
    printf("Available units:\n");
    for (int i = 0; i < converter->count; i++) {
        printf("%d: %s\n", i + 1, converter->units[i].name);
    }
}

double convert(double value, double from_factor, double to_factor) {
    return value * (to_factor / from_factor);
}

int main() {
    UnitConverter converter;
    initUnitConverter(&converter);
    
    // Add some unit conversions
    addUnit(&converter, "meters", 1.0);
    addUnit(&converter, "kilometers", 1000.0);
    addUnit(&converter, "feet", 0.3048);
    addUnit(&converter, "miles", 1609.34);
    addUnit(&converter, "inches", 0.0254);
    addUnit(&converter, "centimeters", 0.01);
    addUnit(&converter, "millimeters", 0.001);
    
    char choice[5];
    
    while (1) {
        displayUnits(&converter);
        printf("Select a conversion or type 'exit' to quit: ");
        scanf("%s", choice);
        
        if (strcmp(choice, "exit") == 0) {
            break;
        }

        int from_index, to_index;
        double value;

        from_index = atoi(choice) - 1;
        if (from_index < 0 || from_index >= converter.count) {
            printf("Invalid selection!\n");
            continue;
        }

        printf("Enter the value in %s: ", converter.units[from_index].name);
        scanf("%lf", &value);

        displayUnits(&converter);
        printf("Convert to (select unit): ");
        scanf("%s", choice);
        to_index = atoi(choice) - 1;

        if (to_index < 0 || to_index >= converter.count) {
            printf("Invalid selection!\n");
            continue;
        }

        double converted_value = convert(value, converter.units[from_index].factor, converter.units[to_index].factor);
        printf("%lf %s is equal to %lf %s\n", value, converter.units[from_index].name, converted_value, converter.units[to_index].name);
    }

    return 0;
}