//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 5
#define MAX_CONVERSIONS 10

struct unit {
    const char *name;
    double factor;
};

static struct unit units[] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000.0},
    {"ft", 0.3048},
    {"in", 0.0254}
};

static int conversion_table[MAX_CONVERSIONS][MAX_UNITS];

void init_conversion_table(void) {
    int i, j;

    for (i = 0; i < MAX_CONVERSIONS; i++) {
        for (j = 0; j < MAX_UNITS; j++) {
            conversion_table[i][j] = 1.0;
        }
    }

    conversion_table[0][0] = 1.0;
    conversion_table[1][0] = 0.01;
    conversion_table[2][0] = 0.001;
    conversion_table[3][0] = 1000.0;
    conversion_table[4][0] = 0.3048;
    conversion_table[5][0] = 0.0254;
}

void convert_unit(double value, int from_unit, int to_unit) {
    if (from_unit >= MAX_UNITS || to_unit >= MAX_UNITS) {
        printf("Invalid unit\n");
        return;
    }

    double factor = conversion_table[from_unit][to_unit];
    if (factor == 0.0) {
        printf("No conversion available\n");
        return;
    }

    value *= factor;

    printf("%.2f %s = %.2f %s\n", value, units[from_unit].name, value / factor, units[to_unit].name);
}

int main(void) {
    init_conversion_table();

    double value = 5.0;

    convert_unit(value, 2, 3);  // Convert 5 cm to meters
    convert_unit(value, 3, 0);  // Convert 5 km to meters
    convert_unit(value, 4, 1);  // Convert 5 ft to inches
    convert_unit(value, 5, 2);  // Convert 5 in to cm

    return 0;
}