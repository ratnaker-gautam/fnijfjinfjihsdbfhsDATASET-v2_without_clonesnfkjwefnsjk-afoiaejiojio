//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    // Initialize units
    units[num_units++] = (Unit) {.name = "m",.factor = 1.0 };
    units[num_units++] = (Unit) {.name = "cm",.factor = 0.01 };
    units[num_units++] = (Unit) {.name = "mm",.factor = 0.001 };
    units[num_units++] = (Unit) {.name = "in",.factor = 0.393701 };

    while (1) {
        printf("Enter a value to convert: ");
        fgets(input, 100, stdin);
        token = strtok(input, " ");

        if (token == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        if (strcmp(token, "quit") == 0) {
            break;
        }

        double value = strtod(token, NULL);
        char *unit_name = strtok(NULL, " ");

        if (unit_name == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        for (int i = 0; i < num_units; i++) {
            if (strcmp(units[i].name, unit_name) == 0) {
                printf("%.2f %s = %.2f %s\n", value, unit_name, value * units[i].factor, units[i+1].name);
                break;
            }
        }
    }

    return 0;
}