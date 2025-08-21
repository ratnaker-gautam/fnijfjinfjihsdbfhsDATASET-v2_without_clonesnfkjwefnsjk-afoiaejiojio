//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_CONVERTER_MODULE_COUNT 5

typedef struct {
    const char* name;
    double factor;
} unit_converter_module_t;

unit_converter_module_t unit_converter_modules[UNIT_CONVERTER_MODULE_COUNT] = {
    {"cm", 10.0 / 3.28084},
    {"m", 1.0},
    {"km", 1000.0 / 3.28084},
    {"in", 2.54 / 3.28084},
    {"ft", 12.0 / 3.28084}
};

void unit_converter_init(void) {
    // Initialize the unit converter modules
    for (int i = 0; i < UNIT_CONVERTER_MODULE_COUNT; i++) {
        unit_converter_modules[i].factor = 1.0;
    }
}

void unit_converter_convert(double value, const char* from_unit, const char* to_unit) {
    // Find the appropriate unit converter module
    int from_idx = 0;
    for (int i = 0; i < UNIT_CONVERTER_MODULE_COUNT; i++) {
        if (strcmp(from_unit, unit_converter_modules[i].name) == 0) {
            from_idx = i;
            break;
        }
    }

    int to_idx = 0;
    for (int i = 0; i < UNIT_CONVERTER_MODULE_COUNT; i++) {
        if (strcmp(to_unit, unit_converter_modules[i].name) == 0) {
            to_idx = i;
            break;
        }
    }

    // Apply the conversion factor
    value *= unit_converter_modules[from_idx].factor;

    // Store the result in the appropriate unit
    value /= unit_converter_modules[to_idx].factor;
}

int main(void) {
    unit_converter_init();

    double value = 5.0;
    unit_converter_convert(value, "cm", "m");
    printf("5.0 cm = %f m\n", value);

    value = 10.0;
    unit_converter_convert(value, "ft", "in");
    printf("10.0 ft = %f in\n", value);

    return 0;
}