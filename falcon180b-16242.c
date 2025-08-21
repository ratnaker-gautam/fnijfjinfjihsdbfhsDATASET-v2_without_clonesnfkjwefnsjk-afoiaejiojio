//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} Unit;

int main() {
    Unit units[MAX_UNITS];
    int num_units = 0;
    char input[100];
    char *token;
    int i;

    units[num_units].name = "meters";
    units[num_units].factor = 1.0;
    num_units++;

    units[num_units].name = "kilometers";
    units[num_units].factor = 0.001;
    num_units++;

    units[num_units].name = "centimeters";
    units[num_units].factor = 100.0;
    num_units++;

    units[num_units].name = "millimeters";
    units[num_units].factor = 1000.0;
    num_units++;

    units[num_units].name = "inches";
    units[num_units].factor = 0.0254;
    num_units++;

    units[num_units].name = "feet";
    units[num_units].factor = 0.3048;
    num_units++;

    units[num_units].name = "yards";
    units[num_units].factor = 0.9144;
    num_units++;

    units[num_units].name = "miles";
    units[num_units].factor = 0.000621371;
    num_units++;

    printf("Enter a value to convert:\n");
    fgets(input, sizeof(input), stdin);
    token = strtok(input, " ");

    while (token!= NULL) {
        for (i = 0; i < num_units; i++) {
            if (strcmp(token, units[i].name) == 0) {
                printf("%.2f %s = %.2f %s\n", atof(input), units[i].name, atof(input) * units[i].factor, units[0].name);
                break;
            }
        }

        if (i == num_units) {
            printf("Invalid unit: %s\n", token);
        }

        token = strtok(NULL, " ");
    }

    return 0;
}