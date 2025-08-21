//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Claude Shannon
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

    units[num_units].name = "m";
    units[num_units].factor = 1.0;
    num_units++;

    while (num_units < MAX_UNITS) {
        printf("Enter unit name: ");
        fgets(input, 100, stdin);
        token = strtok(input, "\n");
        if (token!= NULL) {
            for (i = 0; i < num_units; i++) {
                if (strcmp(token, units[i].name) == 0) {
                    printf("Unit %s already exists.\n", token);
                    break;
                }
            }
            if (i == num_units) {
                units[num_units].name = token;
                printf("Enter unit factor: ");
                fgets(input, 100, stdin);
                units[num_units].factor = atof(input);
                num_units++;
            }
        }
    }

    printf("Enter value to convert: ");
    fgets(input, 100, stdin);
    token = strtok(input, "\n");
    if (token!= NULL) {
        double value = atof(token);
        char from_unit[20];
        char to_unit[20];
        printf("Enter unit to convert from: ");
        fgets(from_unit, 20, stdin);
        printf("Enter unit to convert to: ");
        fgets(to_unit, 20, stdin);

        int from_index = -1;
        int to_index = -1;

        for (i = 0; i < num_units; i++) {
            if (strcmp(from_unit, units[i].name) == 0) {
                from_index = i;
            }
            if (strcmp(to_unit, units[i].name) == 0) {
                to_index = i;
            }
        }

        if (from_index == -1 || to_index == -1) {
            printf("Invalid unit selection.\n");
        } else {
            double result = value * units[from_index].factor / units[to_index].factor;
            printf("%.2f %s = %.2f %s\n", value, from_unit, result, to_unit);
        }
    }

    return 0;
}