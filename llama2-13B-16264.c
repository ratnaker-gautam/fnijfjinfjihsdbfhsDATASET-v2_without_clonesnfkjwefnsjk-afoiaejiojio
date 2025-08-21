//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 5
#define MAX_CONVERTIONS 5

typedef struct {
    char name[50];
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"m", 1},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"mi", 1609.34}
};

void add_conversion(char *from_unit, char *to_unit) {
    unit_t *from = bsearch(&units, from_unit, MAX_UNITS, sizeof(unit_t), (int (*)(const void *, const void *))strcmp);
    unit_t *to = bsearch(&units, to_unit, MAX_UNITS, sizeof(unit_t), (int (*)(const void *, const void *))strcmp);

    if (from && to) {
        double factor = 1;

        if (strcmp(from_unit, to_unit) == 0) {
            factor = 1;
        } else if (strcmp(from_unit, "cm") && strcmp(to_unit, "m") == 0) {
            factor = 0.01;
        } else if (strcmp(from_unit, "mm") && strcmp(to_unit, "m") == 0) {
            factor = 0.001;
        } else if (strcmp(from_unit, "km") && strcmp(to_unit, "mi") == 0) {
            factor = 1000;
        } else if (strcmp(from_unit, "mi") && strcmp(to_unit, "km") == 0) {
            factor = 1609.34;
        } else {
            printf("Invalid conversion: %s to %s\n", from_unit, to_unit);
            return;
        }

        printf("Conversion factor: %f\n", factor);
        return;
    } else {
        printf("Invalid unit: %s\n", from_unit);
        return;
    }
}

int main() {
    char from_unit[50];
    char to_unit[50];

    printf("Enter a unit to convert from: ");
    fgets(from_unit, 50, stdin);

    printf("Enter a unit to convert to: ");
    fgets(to_unit, 50, stdin);

    add_conversion(from_unit, to_unit);

    return 0;
}