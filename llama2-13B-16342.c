//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define UNIT_CONVERTER_MAX_UNITS 10
#define UNIT_CONVERTER_MAX_CONVERSIONS 10

typedef struct unit_converter_t {
    char *name;
    double factor;
} unit_converter_t;

unit_converter_t unit_converters[UNIT_CONVERTER_MAX_UNITS] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000.0},
    {"mi", 1609.344},
    {"ft", 0.3048},
    {"in", 0.0254},
    {"yd", 0.09144},
    {"lb", 0.453592},
    {"oz", 0.0283495}
};

void init_unit_converters(void);
void convert_unit(double value, char *from_unit, char *to_unit);

int main(void) {
    init_unit_converters();

    double value = 5.0;
    char from_unit[] = "ft";
    char to_unit[] = "m";

    convert_unit(value, from_unit, to_unit);

    return 0;
}

void init_unit_converters(void) {
    int i;

    for (i = 0; i < UNIT_CONVERTER_MAX_UNITS; i++) {
        unit_converters[i].name = unit_converters[i].name;
        unit_converters[i].factor = 1.0;
    }
}

void convert_unit(double value, char *from_unit, char *to_unit) {
    int from_index = 0;
    int to_index = 0;

    for (from_index = 0; from_unit[from_index] != '\0'; from_index++) {
        if (from_unit[from_index] == ' ') {
            break;
        }
    }

    for (to_index = 0; to_unit[to_index] != '\0'; to_index++) {
        if (to_unit[to_index] == ' ') {
            break;
        }
    }

    double factor = unit_converters[from_index].factor;

    if (strcmp(from_unit, to_unit) == 0) {
        printf("No conversion needed, value is already in %s\n", to_unit);
    } else {
        value *= factor;
        printf("Value in %s is %f\n", to_unit, value);
    }
}