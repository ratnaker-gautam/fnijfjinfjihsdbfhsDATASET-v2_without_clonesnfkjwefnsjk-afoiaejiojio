//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} unit;

void add_unit(unit *units, int *num_units, char *name, double factor) {
    if (*num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        exit(1);
    }
    units[*num_units].name = strdup(name);
    units[*num_units].factor = factor;
    (*num_units)++;
}

int main() {
    unit units[MAX_UNITS];
    int num_units = 0;

    add_unit(units, &num_units, "meters", 1.0);
    add_unit(units, &num_units, "kilometers", 1000.0);
    add_unit(units, &num_units, "feet", 0.3048);
    add_unit(units, &num_units, "miles", 160934.4);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }
        double value = strtod(token, NULL);
        int unit_index = -1;
        for (int i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, token) == 0) {
                unit_index = i;
                break;
            }
        }
        if (unit_index == -1) {
            printf("Invalid unit: %s\n", token);
        } else {
            double result = value * units[unit_index].factor;
            printf("%f %s = %f %s\n", value, token, result, units[unit_index].name);
        }
    }

    return 0;
}