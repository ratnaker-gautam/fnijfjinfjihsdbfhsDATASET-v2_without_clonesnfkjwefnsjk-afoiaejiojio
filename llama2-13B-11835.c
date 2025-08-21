//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_CONVERSIONS 100

typedef struct unit_converter_t {
    char *name;
    double factor;
} unit_converter_t;

static unit_converter_t unit_converters[UNIT_CONVERTER_MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000.0},
    {"mi", 1609.34},
    {"ft", 0.3048},
    {"in", 0.0254},
    {"yd", 0.09144},
    {"lb", 0.453592},
    {"oz", 0.0283495}
};

static int current_unit = 0;

void unit_converter_init(void) {
    current_unit = 0;
}

void unit_converter_set_unit(char *name) {
    int i;
    for (i = 0; i < UNIT_CONVERTER_MAX_UNITS; i++) {
        if (strcmp(unit_converters[i].name, name) == 0) {
            current_unit = i;
            break;
        }
    }
}

double unit_converter_convert(double value, char *from_unit, char *to_unit) {
    double factor = 1.0;
    int from_index = current_unit;
    int to_index = 0;

    if (from_unit == NULL || to_unit == NULL) {
        return 0.0;
    }

    for (to_index = 0; to_index < UNIT_CONVERTER_MAX_UNITS; to_index++) {
        if (strcmp(unit_converters[to_index].name, from_unit) == 0) {
            break;
        }
    }

    if (to_index == UNIT_CONVERTER_MAX_UNITS) {
        return 0.0;
    }

    factor = unit_converters[to_index].factor;

    return value * factor;
}

int main(void) {
    unit_converter_init();

    double value = 4.5;
    char *from_unit = "m";
    char *to_unit = "ft";

    double converted_value = unit_converter_convert(value, from_unit, to_unit);

    printf("Value in feet: %f\n", converted_value);

    return 0;
}