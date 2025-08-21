//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>

#define MAX_UNITS 10
#define MAX_VALUE 1000000

typedef struct unit {
    const char *name;
    double factor;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"cm", 0.01},
    {"m", 0.1},
    {"km", 100},
    {"mm", 0.001},
    {"in", 0.0833333333333333},
    {"ft", 0.3048},
    {"yd", 0.9144},
    {"mi", 1609.344},
    {"lb", 0.45359237},
    {"oz", 0.028349523125}
};

double convert(double value, const char *from_unit, const char *to_unit) {
    int from_idx = 0;
    int to_idx = 0;
    double factor = 1;

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            from_idx = i;
            break;
        }
    }

    for (int i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            to_idx = i;
            break;
        }
    }

    if (from_idx == -1 || to_idx == -1) {
        return -1;
    }

    factor = units[to_idx].factor / units[from_idx].factor;

    return value * factor;
}

int main() {
    double value = 100;
    const char *from_unit = "cm";
    const char *to_unit = "in";

    value = convert(value, from_unit, to_unit);

    if (value == -1) {
        printf("Invalid unit conversion\n");
        return 1;
    }

    printf("Value in inches: %f\n", value);

    return 0;
}