//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 5

struct unit {
    char symbol[5];
    double value;
};

struct unit units[MAX_UNITS] = {
    {"m", 1},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"inch", 0.0254}
};

void init_units(void) {
    int i;

    for (i = 0; i < MAX_UNITS; i++) {
        units[i].value = 1;
    }
}

double convert_unit(char symbol) {
    int i;

    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].symbol, symbol) == 0) {
            return units[i].value;
        }
    }

    return 0;
}

int main() {
    init_units();

    char input_unit[5];
    char desired_unit[5];

    printf("Enter the input value in meters: ");
    scanf("%4s", input_unit);

    printf("Enter the desired unit (m, cm, mm, km, inch): ");
    scanf("%4s", desired_unit);

    double value = convert_unit(desired_unit);

    printf("The value in %s is %f\n", desired_unit, value);

    return 0;
}