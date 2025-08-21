//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 100

struct unit {
    char *name;
    double factor;
};

struct unit units[MAX_UNITS];
int num_units = 0;

void add_unit(char *name, double factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: too many units defined.\n");
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int find_unit(char *name) {
    int i;
    for (i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <amount> <from_unit> <to_unit>\n", argv[0]);
        exit(1);
    }

    double amount = atof(argv[1]);
    int from_unit_index = find_unit(argv[2]);
    int to_unit_index = find_unit(argv[3]);

    if (from_unit_index == -1 || to_unit_index == -1) {
        printf("Error: invalid unit.\n");
        exit(1);
    }

    double result = amount * units[from_unit_index].factor / units[to_unit_index].factor;

    printf("%.2f %s = %.2f %s\n", amount, argv[2], result, argv[3]);

    return 0;
}