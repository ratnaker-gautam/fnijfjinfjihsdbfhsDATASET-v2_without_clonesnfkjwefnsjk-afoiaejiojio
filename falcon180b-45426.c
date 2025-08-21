//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 1000

struct unit {
    char *name;
    double factor;
};

struct unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Too many units defined.\n");
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("centimeter", 0.01);
    add_unit("millimeter", 0.001);
    add_unit("inch", 0.0254);
    add_unit("foot", 0.3048);
    add_unit("yard", 0.9144);
    add_unit("mile", 160934.4);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }
        int i;
        for (i = 0; i < num_units; i++) {
            if (strcmp(token, units[i].name) == 0) {
                break;
            }
        }
        if (i == num_units) {
            printf("Invalid unit: %s\n", token);
            continue;
        }
        double value = 0.0;
        char *endptr;
        token = strtok(NULL, " ");
        while (token!= NULL) {
            value += atof(token);
            token = strtok(NULL, " ");
        }
        int j;
        for (j = 0; j < num_units; j++) {
            if (strcmp(units[j].name, "meter") == 0) {
                printf("%g %s = %g %s\n", value, units[i].name, value * units[i].factor, units[j].name);
            }
        }
    }
    return 0;
}