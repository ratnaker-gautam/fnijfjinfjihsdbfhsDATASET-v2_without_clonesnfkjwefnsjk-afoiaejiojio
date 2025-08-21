//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 100

typedef struct {
    char *name;
    double factor;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int num_units;
} Conversion;

int main() {
    Conversion conversions[MAX_CONVERSIONS];
    int i, j, k;

    // Initialize conversion table
    for (i = 0; i < MAX_UNITS; i++) {
        conversions[i].units[i].name = "unknown";
        conversions[i].units[i].factor = 1;
    }

    // Add conversions
    conversions[0].units[0].name = "meter";
    conversions[0].units[0].factor = 1;
    conversions[1].units[0].name = "centimeter";
    conversions[1].units[0].factor = 0.01;
    conversions[2].units[0].name = "kilometer";
    conversions[2].units[0].factor = 1000;
    conversions[3].units[0].name = " millimeter";
    conversions[3].units[0].factor = 0.001;

    // Add conversion between units
    for (i = 1; i < MAX_UNITS; i++) {
        for (j = i + 1; j < MAX_UNITS; j++) {
            conversions[i].units[j].name = conversions[i].units[i].name;
            conversions[i].units[j].factor = conversions[i].units[i].factor * conversions[i].units[j].factor;
        }
    }

    // Convert between units
    for (i = 0; i < MAX_CONVERSIONS; i++) {
        printf("Conversion: ");
        for (j = 0; j < MAX_UNITS; j++) {
            if (conversions[i].units[j].name == NULL) break;
            printf("%s (%g) -> ", conversions[i].units[j].name, conversions[i].units[j].factor);
        }
        printf("%s (%g)\n", conversions[i].units[0].name, conversions[i].units[0].factor);
    }

    return 0;
}