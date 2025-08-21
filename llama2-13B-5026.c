//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define UNIT_CONVERTER_MAX_LENGTH 50
#define UNIT_CONVERTER_BASIC_UNITS \
    "cm,m,km,mm,inch,ft,yd,mile"

typedef struct unit_converter_t {
    char *name;
    double factor;
} unit_converter_t;

static unit_converter_t basic_units[] = {
    {"cm", 0.01},
    {"m", 0.1},
    {"km", 100},
    {"mm", 0.001},
    {"inch", 0.0833333333333333},
    {"ft", 12},
    {"yd", 36},
    {"mile", 1609.344}
};

static int unit_converter_get_basic_unit(const char *unit_name) {
    int i;
    for (i = 0; i < sizeof(basic_units) / sizeof(unit_converter_t); i++) {
        if (strcmp(unit_name, basic_units[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

static double unit_converter_convert(double value, int from_unit, int to_unit) {
    double factor = 1;
    for (int i = 0; i < from_unit; i++) {
        factor *= basic_units[i].factor;
    }
    for (int i = 0; i < to_unit; i++) {
        factor /= basic_units[i].factor;
    }
    return value * factor;
}

int main() {
    double value = 4.5;
    int from_unit = unit_converter_get_basic_unit("cm");
    int to_unit = unit_converter_get_basic_unit("mile");
    double converted_value = unit_converter_convert(value, from_unit, to_unit);
    printf("The value of 4.5 cm is equal to %f miles.\n", converted_value);
    return 0;
}