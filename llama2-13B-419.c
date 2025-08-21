//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 6
#define MAX_VALUE 100000

struct unit {
    const char *name;
    double factor;
};

static struct unit units[MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"mi", 1609.344},
    {"ft", 3.28084},
};

double convert(double value, const char *from_unit, const char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    double factor = units[i].factor;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, to_unit) == 0) {
            break;
        }
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", to_unit);
        return 0;
    }
    return value * factor / units[i].factor;
}

int main() {
    double value = 50;
    char from_unit[] = "m";
    char to_unit[] = "ft";

    printf("Value in %s is %f\n", from_unit, value);
    value = convert(value, from_unit, to_unit);
    printf("Value in %s is %f\n", to_unit, value);

    return 0;
}