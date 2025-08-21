//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define UNIT_CONVERTER_MAX_LENGTH 256
#define UNIT_CONVERTER_UNIT_COUNT 10

typedef struct unit_converter_t {
    char *name;
    double factor;
} unit_converter_t;

static unit_converter_t unit_converters[UNIT_CONVERTER_UNIT_COUNT] = {
    {"cm", 1.0 / 100.0},
    {"m", 1.0 / 1000.0},
    {"km", 1.0 / 100000.0},
    {"mm", 1.0 / 10.0},
    {"in", 1.0 / 25.4},
    {"ft", 1.0 / 3.28084},
    {"yd", 1.0 / 9.144},
    {"mile", 1.0 / 1609.344},
    {"kg", 1.0 / 1000.0},
    {"g", 1.0 / 100.0},
    {"lb", 1.0 / 453.592}
};

void unit_converter_init(void) {
    int i;
    for (i = 0; i < UNIT_CONVERTER_UNIT_COUNT; i++) {
        unit_converters[i].name = malloc(strlen("UNIT_CONVERTER_UNIT_COUNT") + 1);
        sprintf(unit_converters[i].name, "UNIT_CONVERTER_UNIT_COUNT");
    }
}

void unit_converter_destroy(void) {
    int i;
    for (i = 0; i < UNIT_CONVERTER_UNIT_COUNT; i++) {
        free(unit_converters[i].name);
    }
}

double unit_converter_convert(const char *input_unit, const char *output_unit) {
    int input_index = 0, output_index = 0;
    double input_value = 0.0, output_value = 0.0;
    char input_unit_buffer[UNIT_CONVERTER_MAX_LENGTH], output_unit_buffer[UNIT_CONVERTER_MAX_LENGTH];

    // Check if the input unit is valid
    if (strchr(input_unit, '_') == NULL) {
        fprintf(stderr, "Invalid input unit: %s\n", input_unit);
        return 0.0;
    }

    // Check if the output unit is valid
    if (strchr(output_unit, '_') == NULL) {
        fprintf(stderr, "Invalid output unit: %s\n", output_unit);
        return 0.0;
    }

    // Get the input and output unit names
    strcpy(input_unit_buffer, input_unit);
    strcpy(output_unit_buffer, output_unit);

    // Find the input and output unit indices
    for (int i = 0; i < UNIT_CONVERTER_UNIT_COUNT; i++) {
        if (strcmp(unit_converters[i].name, input_unit_buffer) == 0) {
            input_index = i;
            break;
        }
    }

    for (int i = 0; i < UNIT_CONVERTER_UNIT_COUNT; i++) {
        if (strcmp(unit_converters[i].name, output_unit_buffer) == 0) {
            output_index = i;
            break;
        }
    }

    // Convert the input value to the output unit
    input_value = unit_converters[input_index].factor * input_value;

    // Convert the output value from the output unit to the input unit
    output_value = unit_converters[output_index].factor * input_value;

    return output_value;
}

int main(void) {
    unit_converter_init();

    printf("Welcome to the Unit Converter!\n");

    char input_unit[UNIT_CONVERTER_MAX_LENGTH];
    char output_unit[UNIT_CONVERTER_MAX_LENGTH];

    printf("Enter the input value in %s: ", "cm");
    fgets(input_unit, UNIT_CONVERTER_MAX_LENGTH, stdin);

    printf("Enter the output unit: ");
    fgets(output_unit, UNIT_CONVERTER_MAX_LENGTH, stdin);

    double result = unit_converter_convert(input_unit, output_unit);

    printf("The result is %f %s\n", result, output_unit);

    unit_converter_destroy();

    return 0;
}