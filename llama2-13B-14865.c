//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold the units and their conversions
struct unit {
    const char *name;
    double factor;
};

// Define a list of units and their conversions
static struct unit units[] = {
    {"cm", 10.0},
    {"m", 100.0},
    {"km", 100000.0},
    {"mm", 0.1},
    {"in", 2.54},
    {"ft", 12.0},
    {"yd", 36.0},
    {"mi", 1609.344},
    {"pt", 0.0625},
    {"lb", 0.453592},
    {"oz", 0.0283495},
    {"gal", 3.785014},
    {"fl oz", 0.0625},
    {"cup", 0.23658827},
    {"pint", 0.47368417},
    {"qt", 0.94635295}
};

// Define a function to convert between units
void convert(double value, const struct unit *from_unit, const struct unit *to_unit) {
    double factor = from_unit->factor / to_unit->factor;
    value *= factor;
    printf("%.2f %s = %.2f %s\n", value, from_unit->name, value, to_unit->name);
}

int main() {
    double value = 5.0;

    // Convert 5 cm to inches
    convert(value, &units[0], &units[2]);

    // Convert 10 m to yards
    convert(value, &units[1], &units[3]);

    // Convert 20 kg to pounds
    convert(value, &units[4], &units[5]);

    // Convert 1 gal to fluid ounces
    convert(value, &units[7], &units[8]);

    return 0;
}