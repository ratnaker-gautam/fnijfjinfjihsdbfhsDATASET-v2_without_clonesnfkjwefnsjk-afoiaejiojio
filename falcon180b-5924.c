//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 100
#define MAX_CONVERSION_FACTORS 100

typedef struct {
    char *name;
    double conversion_factor;
} Unit;

Unit units[MAX_UNITS];
int num_units;

double convert(char *from_unit, char *to_unit, double value) {
    int i, j;
    for (i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, from_unit) == 0) {
            for (j = 0; j < num_units; j++) {
                if (strcmp(units[j].name, to_unit) == 0) {
                    return value * units[i].conversion_factor / units[j].conversion_factor;
                }
            }
        }
    }
    printf("Invalid unit conversion: %s to %s\n", from_unit, to_unit);
    exit(1);
}

int main() {
    char input[100];
    char *token;
    int i;

    printf("Welcome to the Unit Converter!\n");
    printf("Enter units and their conversion factors in the following format:\n");
    printf("unit1 conversion_factor1\n");
    printf("unit2 conversion_factor2\n");
    printf("...\n");
    printf("Press enter when done.\n");

    fgets(input, 100, stdin);

    num_units = 0;
    token = strtok(input, " \n");
    while (token!= NULL) {
        if (num_units >= MAX_UNITS) {
            printf("Maximum number of units exceeded.\n");
            exit(1);
        }
        units[num_units].name = strdup(token);
        units[num_units].conversion_factor = 1; // default conversion factor is 1
        token = strtok(NULL, " \n");
        num_units++;
    }

    while (1) {
        printf("Enter a value to convert:\n");
        fgets(input, 100, stdin);
        token = strtok(input, " \n");
        if (token == NULL) {
            continue;
        }
        for (i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, token) == 0) {
                printf("Enter the unit to convert to:\n");
                fgets(input, 100, stdin);
                token = strtok(input, " \n");
                if (token == NULL) {
                    continue;
                }
                for (i = 0; i < num_units; i++) {
                    if (strcmp(units[i].name, token) == 0) {
                        double value = atof(input);
                        double result = convert(units[i].name, token, value);
                        printf("%.2f %s = %.2f %s\n", value, units[i].name, result, token);
                        break;
                    }
                }
                break;
            }
        }
    }

    return 0;
}