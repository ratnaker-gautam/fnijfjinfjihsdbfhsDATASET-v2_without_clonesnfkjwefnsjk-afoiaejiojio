//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 20

struct unit {
    char *name;
    double factor;
};

struct unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units!\n");
        return;
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

struct unit *get_unit(char *name) {
    int i;
    for (i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, name) == 0) {
            return &units[i];
        }
    }
    return NULL;
}

double convert(double value, struct unit *from_unit, struct unit *to_unit) {
    return value * from_unit->factor / to_unit->factor;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("gram", 1.0);
    add_unit("kilogram", 1000.0);
    add_unit("second", 1.0);
    add_unit("minute", 60.0);
    add_unit("hour", 3600.0);
    add_unit("celsius", 1.0);
    add_unit("fahrenheit", 1.8);
    add_unit("kelvin", 1.0);

    char input[100];
    while (1) {
        printf("Enter a conversion (e.g. 10 meters to feet):\n");
        fgets(input, sizeof(input), stdin);
        char *from_unit_name = strtok(input, " ");
        char *to_unit_name = strtok(NULL, " ");
        double value = strtod(strtok(NULL, " "), NULL);

        struct unit *from_unit = get_unit(from_unit_name);
        struct unit *to_unit = get_unit(to_unit_name);

        if (from_unit == NULL || to_unit == NULL) {
            printf("Error: Invalid unit!\n");
        } else {
            double result = convert(value, from_unit, to_unit);
            printf("%g %s = %g %s\n", value, from_unit->name, result, to_unit->name);
        }
    }

    return 0;
}