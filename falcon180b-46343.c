//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 10

struct unit {
    char *name;
    double factor;
};

int main() {
    int i, j, n;
    char input[100];
    struct unit units[MAX_UNITS];
    struct unit *selected_unit;

    for (i = 0; i < MAX_UNITS; i++) {
        units[i].name = malloc(20 * sizeof(char));
        units[i].factor = 1;
    }

    units[0].name = "m";
    units[0].factor = 1;

    units[1].name = "cm";
    units[1].factor = 0.01;

    units[2].name = "mm";
    units[2].factor = 0.001;

    units[3].name = "km";
    units[3].factor = 1000;

    units[4].name = "in";
    units[4].factor = 0.0254;

    units[5].name = "ft";
    units[5].factor = 0.3048;

    units[6].name = "yd";
    units[6].factor = 0.9144;

    units[7].name = "mi";
    units[7].factor = 160934.4;

    units[8].name = "lb";
    units[8].factor = 0.453592;

    units[9].name = "kg";
    units[9].factor = 2.20462;

    printf("Enter the unit you want to convert from: ");
    scanf("%s", input);

    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(input, units[i].name) == 0) {
            selected_unit = &units[i];
            break;
        }
    }

    printf("Enter the value you want to convert: ");
    scanf("%lf", &n);

    printf("Enter the unit you want to convert to: ");
    scanf("%s", input);

    for (j = 0; j < MAX_UNITS; j++) {
        if (strcmp(input, units[j].name) == 0) {
            printf("%.2lf %s = %.2lf %s\n", n * selected_unit->factor, selected_unit->name, n / units[j].factor, units[j].name);
            break;
        }
    }

    return 0;
}