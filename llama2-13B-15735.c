//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: artistic
// Unit Converter

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5
#define MAX_VALUES 5

typedef struct {
    char name[20];
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"cm", 10},
    {"m", 100},
    {"km", 100000},
    {"g", 1000},
    {"kg", 1000000}
};

unit_t *get_unit(char *name) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, name) == 0) {
            return &units[i];
        }
    }
    return NULL;
}

double convert(double value, char *from_unit, char *to_unit) {
    unit_t *from_unit_struct, *to_unit_struct;
    from_unit_struct = get_unit(from_unit);
    to_unit_struct = get_unit(to_unit);
    if (from_unit_struct == NULL || to_unit_struct == NULL) {
        printf("Invalid unit\n");
        return 0;
    }
    return value * from_unit_struct->value / to_unit_struct->value;
}

int main() {
    double value, result;
    char from_unit[20], to_unit[20];

    // Example conversions
    value = 5;
    strcpy(from_unit, "cm");
    strcpy(to_unit, "m");
    result = convert(value, from_unit, to_unit);
    printf("5 cm = %f m\n", result);

    value = 10;
    strcpy(from_unit, "g");
    strcpy(to_unit, "kg");
    result = convert(value, from_unit, to_unit);
    printf("10 g = %f kg\n", result);

    return 0;
}