//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PRECISION 3

// Define a struct to hold unit information
typedef struct {
    char *name;
    double factor;
} Unit;

// Define an array to hold all available units
 Unit units[] = {
    {"m", 1.0}, {"cm", 0.01}, {"mm", 0.001},
    {"km", 1000}, {"mi", 1609.34}, {"ft", 0.3048},
    {"in", 0.0254}, {"yd", 0.9144}, {"mile", 1609.34},
    {"kg", 0.001}, {"g", 0.000001}, {"oz", 0.0283168},
    {"lb", 0.45359237}, {"ton", 1000000},
    {"°C", 0.01}, {"°F", 1.8 * 0.01},
    {"mph", 2.23693695}, {"km/h", 3.6}, {"ft/s", 3.28083987},
    {"in/s", 0.08689755}, {"yd/s", 0.9144}, {"mi/h", 555.673828}
};

// Define a function to convert between units
void convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(units[0])) {
        printf("Invalid unit: %s\n", from_unit);
        return;
    }
    value *= units[i].factor;
    value /= units[i].factor;
    sprintf(from_unit, "%.3g %s", value, to_unit);
}

int main() {
    double value = 5.0;
    char from_unit[] = "ft";
    char to_unit[] = "m";

    convert(value, from_unit, to_unit);
    printf("%.3g %s\n", value, to_unit);

    value = 10.0;
    from_unit[0] = 'm';
    to_unit[0] = 'ft';

    convert(value, from_unit, to_unit);
    printf("%.3g %s\n", value, to_unit);

    return 0;
}