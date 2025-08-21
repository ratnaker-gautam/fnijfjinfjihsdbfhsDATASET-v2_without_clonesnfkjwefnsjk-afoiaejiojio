//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10

struct unit {
    char *name;
    double factor;
};

int main() {
    struct unit units[MAX_UNITS];
    int num_units = 0;
    char input[100];
    char *token;
    int i;

    // Initialize units
    units[num_units++] = (struct unit) {
       .name = "meter",
       .factor = 1.0
    };
    units[num_units++] = (struct unit) {
       .name = "kilometer",
       .factor = 1000.0
    };
    units[num_units++] = (struct unit) {
       .name = "centimeter",
       .factor = 0.01
    };
    units[num_units++] = (struct unit) {
       .name = "millimeter",
       .factor = 0.001
    };
    units[num_units++] = (struct unit) {
       .name = "inch",
       .factor = 0.0254
    };
    units[num_units++] = (struct unit) {
       .name = "foot",
       .factor = 0.3048
    };
    units[num_units++] = (struct unit) {
       .name = "yard",
       .factor = 0.9144
    };
    units[num_units++] = (struct unit) {
       .name = "mile",
       .factor = 160934.4
    };
    units[num_units++] = (struct unit) {
       .name = "ounce",
       .factor = 0.0283495
    };
    units[num_units++] = (struct unit) {
       .name = "pound",
       .factor = 0.453592
    };

    // Get user input
    printf("Enter a value and its unit (e.g. 10 meter):\n");
    fgets(input, 100, stdin);

    // Parse input
    token = strtok(input, " ");
    while (token!= NULL) {
        for (i = 0; i < num_units; i++) {
            if (strcmp(token, units[i].name) == 0) {
                printf("%.2f %s = %.2f %s\n", atof(token), units[i].name, atof(token) * units[i].factor, units[i+1].name);
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return 0;
}