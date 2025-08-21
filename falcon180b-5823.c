//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 10
#define MAX_UNITS_LEN 20
#define MAX_CONVERSIONS_LEN 50

typedef struct {
    char unit[MAX_UNITS_LEN];
    double factor;
} unit_t;

typedef struct {
    char from_unit[MAX_UNITS_LEN];
    char to_unit[MAX_UNITS_LEN];
    unit_t *conversions[MAX_CONVERSIONS];
    int num_conversions;
} conversion_t;

void add_conversion(conversion_t *c, char *from_unit, char *to_unit, double factor) {
    if (c->num_conversions >= MAX_CONVERSIONS) {
        printf("Error: Too many conversions\n");
        return;
    }
    unit_t *u = malloc(sizeof(unit_t));
    strcpy(u->unit, to_unit);
    u->factor = factor;
    c->conversions[c->num_conversions++] = u;
}

int main() {
    conversion_t c;
    strcpy(c.from_unit, "m");
    strcpy(c.to_unit, "ft");
    add_conversion(&c, "m", "ft", 3.28084);
    add_conversion(&c, "km", "mi", 0.621371);
    add_conversion(&c, "kg", "lb", 2.20462);
    add_conversion(&c, "l", "gal", 0.264172);
    add_conversion(&c, "c", "f", 1.8);
    add_conversion(&c, "c", "k", 1);
    char input[MAX_UNITS_LEN];
    while (1) {
        printf("Enter a unit to convert from: ");
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        unit_t *u = NULL;
        int i;
        for (i = 0; i < c.num_conversions; i++) {
            if (strcmp(c.conversions[i]->unit, input) == 0) {
                u = c.conversions[i];
                break;
            }
        }
        if (u == NULL) {
            printf("Error: Unit not found\n");
            continue;
        }
        printf("Enter a value to convert: ");
        double value;
        scanf("%lf", &value);
        printf("%.2lf %s = %.2lf %s\n", value, input, value * u->factor, u->unit);
    }
    return 0;
}