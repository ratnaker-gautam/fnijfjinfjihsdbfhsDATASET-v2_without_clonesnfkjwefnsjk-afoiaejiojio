//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define UNIT_CONVERTER_MAX_LENGTH 20
#define UNIT_CONVERTER_UNITS \
    "km,m,cm,mm,in,ft,yd,mi,pt,px,deg,rad,grad,mph,kph,mps,kt"

typedef struct unit_converter_t {
    char *unit;
    double value;
} unit_converter_t;

static unit_converter_t units[20];
static int current_unit = 0;

void init_units(void) {
    int i;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        units[i].unit = UNIT_CONVERTER_UNITS[i];
        units[i].value = 1.0;
    }
}

void add_unit(char *unit) {
    int i;
    for (i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(units[i].unit, unit) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(units[0])) {
        units[i].unit = unit;
        units[i].value = 1.0;
    }
}

void convert(char *from_unit, char *to_unit) {
    double from_value = atof(from_unit);
    double to_value = 0;
    int i = 0;
    for (; i < current_unit; i++) {
        if (strcmp(units[i].unit, from_unit) == 0) {
            break;
        }
    }
    if (i == current_unit) {
        add_unit(from_unit);
        i = current_unit - 1;
    }
    for (; i < current_unit; i++) {
        if (strcmp(units[i].unit, to_unit) == 0) {
            to_value = units[i].value * from_value;
            break;
        }
    }
    if (i == current_unit) {
        add_unit(to_unit);
        i = current_unit - 1;
    }
    printf("%s = %f %s\n", to_unit, to_value, units[i].unit);
}

int main(void) {
    srand(time(NULL));
    init_units();
    char from_unit[UNIT_CONVERTER_MAX_LENGTH];
    char to_unit[UNIT_CONVERTER_MAX_LENGTH];
    printf("Enter from unit: ");
    fgets(from_unit, UNIT_CONVERTER_MAX_LENGTH, stdin);
    printf("Enter to unit: ");
    fgets(to_unit, UNIT_CONVERTER_MAX_LENGTH, stdin);
    convert(from_unit, to_unit);
    return 0;
}