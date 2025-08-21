//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROTECTED

#ifdef PROTECTED
#pragma comment(protected)
#endif

typedef struct Conversion {
    int from_unit;
    int to_unit;
    double conversion_factor;
} Conversion;

Conversion conversions[] = {
    {
        .from_unit = 1,
        .to_unit = 2,
        .conversion_factor = 2.5
    },
    {
        .from_unit = 2,
        .to_unit = 3,
        .conversion_factor = 0.8
    },
    {
        .from_unit = 3,
        .to_unit = 4,
        .conversion_factor = 1.6
    }
};

void convert_units(double value, int from_unit, int to_unit) {
    int i = 0;

    for (i = 0; i < sizeof(conversions) / sizeof(Conversion); i++) {
        if (conversions[i].from_unit == from_unit && conversions[i].to_unit == to_unit) {
            double conversion_factor = conversions[i].conversion_factor;
            double converted_value = value * conversion_factor;
            printf("%f", converted_value);
            break;
        }
    }

    if (i == sizeof(conversions) / sizeof(Conversion)) {
        printf("Error: Unit conversion not found");
    }
}

int main() {
    convert_units(5, 1, 2);
    convert_units(10, 2, 3);
    convert_units(15, 3, 4);

    return 0;
}