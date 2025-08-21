//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define UNIT_COUNT 12
#define UNIT_NAMES \
    "cm", "m", "km", "mm", "inch", "ft", "yard", "mile", "pixel", "point"

typedef struct {
    char name[4];
    double factor;
} unit_t;

static unit_t units[UNIT_COUNT] = {
    {"cm", 1.0},
    {"m", 10.0},
    {"km", 100.0},
    {"mm", 0.1},
    {"inch", 0.3937},
    {"ft", 12.0},
    {"yard", 36.0},
    {"mile", 1609.34},
    {"pixel", 0.000001},
    {"point", 0.0000001}
};

void print_units(void) {
    for (int i = 0; i < UNIT_COUNT; i++) {
        printf("%s: %f\n", units[i].name, units[i].factor);
    }
}

double convert(double value, char from_unit[4], char to_unit[4]) {
    int from_index = 0;
    int to_index = 0;

    for (int i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            from_index = i;
            break;
        }
    }

    for (int i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            to_index = i;
            break;
        }
    }

    return value * units[from_index].factor / units[to_index].factor;
}

int main(void) {
    print_units();

    double height = 180; // inch
    double width = 240; // pixel

    double height_cm = convert(height, "inch", "cm");
    double width_pixel = convert(width, "pixel", "point");

    printf("Height in cm: %f\n", height_cm);
    printf("Width in point: %f\n", width_pixel);

    return 0;
}