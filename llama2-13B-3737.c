//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5
#define MAX_CONVERTIONS 5

typedef struct {
    char *name;
    double factor;
} unit_t;

static unit_t units[MAX_UNITS] = {
    {"cm", 1.0},
    {"m", 100.0},
    {"km", 100000.0},
    {"mm", 0.1},
    {"inch", 0.3937007874015748}
};

static int current_unit = 0;

void init_units(void) {
    current_unit = 0;
}

void set_unit(char *name) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(name, units[i].name) == 0) {
            current_unit = i;
            break;
        }
    }
}

double convert(double value, char *from_unit, char *to_unit) {
    double factor = units[current_unit].factor;
    if (strcmp(from_unit, to_unit) == 0) {
        return value;
    } else {
        for (int i = 0; i < MAX_UNITS; i++) {
            if (strcmp(from_unit, units[i].name) == 0) {
                factor = units[i].factor;
                break;
            }
        }
    }
    return value * factor;
}

int main(void) {
    init_units();

    double value = 10.5;
    char from_unit[] = "cm";
    char to_unit[] = "inch";

    printf("Value in cm: %f\n", value);
    printf("Value in inch: %f\n", convert(value, from_unit, to_unit));

    return 0;
}