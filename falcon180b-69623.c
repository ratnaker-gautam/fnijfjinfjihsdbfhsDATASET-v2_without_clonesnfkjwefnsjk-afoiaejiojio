//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} unit;

int main() {
    unit units[MAX_UNITS];
    int num_units = 0;
    char input[100];
    char *token;
    double value;

    // Initialize units
    units[num_units++] = (unit) {"meter", 1.0};
    units[num_units++] = (unit) {"centimeter", 0.01};
    units[num_units++] = (unit) {"millimeter", 0.001};
    units[num_units++] = (unit) {"kilometer", 1000.0};
    units[num_units++] = (unit) {"inch", 0.0254};
    units[num_units++] = (unit) {"foot", 0.3048};
    units[num_units++] = (unit) {"yard", 0.9144};
    units[num_units++] = (unit) {"mile", 1609.34};
    units[num_units++] = (unit) {"pound", 0.453592};
    units[num_units++] = (unit) {"ounce", 0.0283495};

    // Get user input
    printf("Enter a value to convert:\n");
    fgets(input, 100, stdin);

    // Parse input
    token = strtok(input, " ");
    while (token!= NULL) {
        value = strtod(token, NULL);

        for (int i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, token) == 0) {
                printf("%s = %.2f %s\n", units[i].name, value * units[i].factor, token);
                break;
            }
        }

        token = strtok(NULL, " ");
    }

    return 0;
}