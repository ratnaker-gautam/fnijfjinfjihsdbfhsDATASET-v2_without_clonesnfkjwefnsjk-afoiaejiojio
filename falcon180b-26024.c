//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

struct unit {
    char name[20];
    double factor;
};

void add_unit(struct unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        return;
    }

    strcpy(units[*num_units].name, name);
    units[*num_units].factor = factor;
    (*num_units)++;
}

int main() {
    int num_units = 0;
    struct unit units[MAX_UNITS];

    // Add some units
    add_unit(units, &num_units, "meter", 1.0);
    add_unit(units, &num_units, "kilometer", 1000.0);
    add_unit(units, &num_units, "centimeter", 0.01);
    add_unit(units, &num_units, "millimeter", 0.001);

    // Convert some values
    double value = 10.0;
    char from_unit[20] = "meter";
    char to_unit[20] = "kilometer";

    int from_index = -1;
    int to_index = -1;

    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            from_index = i;
        } else if (strcmp(units[i].name, to_unit) == 0) {
            to_index = i;
        }
    }

    if (from_index == -1 || to_index == -1) {
        printf("Error: Invalid units.\n");
        return 1;
    }

    value *= units[from_index].factor;
    value /= units[to_index].factor;

    printf("%.2f %s = %.2f %s\n", value, from_unit, value, to_unit);

    return 0;
}