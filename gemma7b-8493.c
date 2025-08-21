//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: configurable
#include <stdio.h>
#include <math.h>

#define MAX_CONVERTIONS 10

typedef struct Conversion {
    char from_unit;
    char to_unit;
    double conversion_factor;
} Conversion;

Conversion conversions[MAX_CONVERTIONS] = {
    {'m', 'kg', 1000.0},
    {'kg', 'g', 1000.0},
    {'g', 'mg', 1000.0},
    {'L', 'ml', 1000.0},
    {'ml', 'L', 0.001},
    {'km', 'm', 1000.0},
    {'h', 'min', 60.0},
    {'min', 'sec', 60.0},
    {'sec', 'ms', 1000.0},
    {'°C', '°F', (double)5.0 / 9.0 + 32.0}
};

double convert_unit(char from_unit, char to_unit, double value) {
    double conversion_factor = 0.0;
    for (int i = 0; i < MAX_CONVERTIONS; i++) {
        if (conversions[i].from_unit == from_unit && conversions[i].to_unit == to_unit) {
            conversion_factor = conversions[i].conversion_factor;
        }
    }

    if (conversion_factor == 0.0) {
        return -1.0;
    }

    return value * conversion_factor;
}

int main() {
    double value = 10.0;
    char from_unit = 'kg';
    char to_unit = 'g';

    double converted_value = convert_unit(from_unit, to_unit, value);

    if (converted_value != -1.0) {
        printf("%f %s is equal to %f %s\n", value, from_unit, converted_value, to_unit);
    } else {
        printf("Conversion not found\n");
    }

    return 0;
}