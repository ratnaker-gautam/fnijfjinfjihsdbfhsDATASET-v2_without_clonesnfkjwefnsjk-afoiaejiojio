//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_VALUE 1000000000

struct unit_converter {
    char *name;
    double value;
};

static struct unit_converter units[UNIT_CONVERTER_MAX_UNITS] = {
    {"m", 1},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"mi", 1609.344},
    {"ft", 3.28084},
    {"yd", 0.9144},
    {"in", 0.027778},
    {"pt", 0.000027778},
    {"gal", 0.0000023664},
};

void unit_converter_init(void) {
    srand(time(NULL));
}

void unit_converter_convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    double converted_value = 0;

    for (i = 0; i < UNIT_CONVERTER_MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            converted_value = value * units[i].value;
            break;
        }
    }

    if (i == UNIT_CONVERTER_MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return;
    }

    printf("%.2f %s = %.2f %s\n", value, from_unit, converted_value, to_unit);
}

int main(void) {
    unit_converter_init();

    double value = 50.5;
    char from_unit[] = "ft";
    char to_unit[] = "m";

    unit_converter_convert(value, from_unit, to_unit);

    return 0;
}