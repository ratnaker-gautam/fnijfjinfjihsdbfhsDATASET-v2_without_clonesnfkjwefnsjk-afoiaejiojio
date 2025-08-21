//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} Unit;

int main() {
    int num_units = 0;
    Unit units[MAX_UNITS];
    char input[100];

    printf("Enter the name and factor of each unit (up to %d units):\n", MAX_UNITS);
    while (num_units < MAX_UNITS && fgets(input, sizeof(input), stdin)!= NULL) {
        char *name = strtok(input, " ");
        double factor = strtod(strtok(NULL, " "), NULL);
        units[num_units].name = name;
        units[num_units].factor = factor;
        num_units++;
    }

    printf("Enter the value and units to convert from:\n");
    fgets(input, sizeof(input), stdin);
    char *from_unit_name = strtok(input, " ");

    printf("Enter the units to convert to:\n");
    fgets(input, sizeof(input), stdin);
    char *to_unit_name = strtok(input, " ");

    double value = strtod(strtok(NULL, " "), NULL);
    int from_unit_index = -1;
    int to_unit_index = -1;

    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, from_unit_name) == 0) {
            from_unit_index = i;
        }
        if (strcmp(units[i].name, to_unit_name) == 0) {
            to_unit_index = i;
        }
    }

    if (from_unit_index == -1 || to_unit_index == -1) {
        printf("Invalid units specified.\n");
        return 1;
    }

    double result = value * units[from_unit_index].factor / units[to_unit_index].factor;

    printf("%.2f %s = %.2f %s\n", value, from_unit_name, result, to_unit_name);

    return 0;
}