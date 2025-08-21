//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 10
#define MAX_CONVERTIONS 5

struct unit {
    char *name;
    double factor;
};

struct conversion {
    char *from;
    char *to;
    double factor;
};

int main() {
    struct unit units[MAX_UNITS] = {
        {"inch", 2.54},
        {"foot", 12},
        {"yard", 36},
        {"mile", 5280},
        {"kilometer", 1000}
    };

    struct conversion conversions[MAX_CONVERTIONS] = {
        {"inch", "foot", 12},
        {"foot", "yard", 3},
        {"yard", "mile", 1760},
        {"mile", "kilometer", 1.60934}
    };

    int unit_index, conversion_index;
    char input[100];
    double output;

    printf("Welcome to the Unit Converter! (c) Ken Thompson 1978\n");

    while (1) {
        printf("Enter a unit: ");
        fgets(input, 100, stdin);
        unit_index = strtol(input, NULL, 0);
        if (unit_index < 0 || unit_index >= MAX_UNITS) {
            printf("Invalid unit\n");
            continue;
        }

        printf("Enter a value: ");
        double value = strtod(input, NULL);

        for (conversion_index = 0; conversion_index < MAX_CONVERTIONS; conversion_index++) {
            if (strcmp(units[unit_index].name, conversions[conversion_index].from) == 0) {
                break;
            }
        }

        if (conversion_index == MAX_CONVERTIONS) {
            printf("No conversion found\n");
            continue;
        }

        output = value * conversions[conversion_index].factor;
        printf("%s is %g %s\n", units[unit_index].name, output, conversions[conversion_index].to);
    }

    return 0;
}