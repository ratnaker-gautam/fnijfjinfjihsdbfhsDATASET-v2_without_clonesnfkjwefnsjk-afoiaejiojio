//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_UNITS 10

struct unit_conversion {
    char *name;
    double factor;
};

struct unit_conversion units[MAX_NUM_UNITS];
int num_units;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_NUM_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        return;
    }
    units[num_units].name = name;
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    setlocale(LC_ALL, "");
    char input[MAX_LINE_LENGTH];
    char *token;
    char *endptr;
    double value;
    int i;

    printf("Welcome to the Unit Converter!\n");
    printf("Enter the value to convert:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);
    value = strtod(input, &endptr);

    printf("Enter the unit to convert from:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);
    token = strtok(input, "\n");
    for (i = 0; i < num_units; i++) {
        if (strcmp(token, units[i].name) == 0) {
            break;
        }
    }
    if (i == num_units) {
        printf("Error: Invalid unit.\n");
        return 1;
    }

    printf("Enter the unit to convert to:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);
    token = strtok(input, "\n");
    for (i = 0; i < num_units; i++) {
        if (strcmp(token, units[i].name) == 0) {
            break;
        }
    }
    if (i == num_units) {
        printf("Error: Invalid unit.\n");
        return 1;
    }

    value *= units[i].factor;
    value /= units[num_units - 1].factor;

    printf("%.2f %s = %.2f %s\n", value, units[i].name, value, units[num_units - 1].name);
    return 0;
}