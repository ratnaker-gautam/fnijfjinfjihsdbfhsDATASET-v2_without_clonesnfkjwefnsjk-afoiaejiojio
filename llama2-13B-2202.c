//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_LENGTH 20

typedef struct {
    char name[MAX_LENGTH];
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"inch", 1},
    {"foot", 12},
    {"yard", 36},
    {"mile", 5280},
    {"centimeter", 0.01},
    {"meter", 0.01},
    {"kilometer", 0.001},
    {"gram", 0.001},
    {"kilogram", 1000},
    {"ounce", 0.0283495},
    {"pound", 16.018437}
};

void init_units(void);
void convert_unit(unit_t *from, unit_t *to, double value);

int main(void) {
    init_units();

    double length = 5;  // inch
    convert_unit(&units[0], &units[1], length);
    printf("5 inches = %f feet\n", units[1].value);

    length = 10;  // foot
    convert_unit(&units[1], &units[2], length);
    printf("10 feet = %f yards\n", units[2].value);

    length = 20;  // yard
    convert_unit(&units[2], &units[3], length);
    printf("20 yards = %f miles\n", units[3].value);

    return 0;
}

void init_units(void) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        units[i].value = 1;
    }
}

void convert_unit(unit_t *from, unit_t *to, double value) {
    double factor = from->value / to->value;
    to->value = value * factor;
}