//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_UNITS 20

typedef struct {
    char *name;
    float factor;
} Unit;

Unit units[MAX_UNITS];
int num_units;

void add_unit(char *name, float factor) {
    if (num_units >= MAX_UNITS) {
        printf("Error: Maximum number of units reached.\n");
        exit(1);
    }
    units[num_units].name = strdup(name);
    units[num_units].factor = factor;
    num_units++;
}

int main() {
    add_unit("meter", 1.0);
    add_unit("kilometer", 1000.0);
    add_unit("centimeter", 0.01);
    add_unit("millimeter", 0.001);
    add_unit("inch", 0.0254);
    add_unit("foot", 0.3048);
    add_unit("yard", 0.9144);
    add_unit("mile", 160934.4);
    add_unit("liter", 1.0);
    add_unit("milliliter", 0.001);
    add_unit("gallon", 3.78541);
    add_unit("ounce", 0.0295735);
    add_unit("pound", 0.453592);
    add_unit("gram", 0.001);
    add_unit("kilogram", 1000.0);
    add_unit("second", 1.0);
    add_unit("minute", 60.0);
    add_unit("hour", 3600.0);
    add_unit("day", 86400.0);
    add_unit("week", 604800.0);

    int choice;
    float value, result;
    char unit_name[20];

    do {
        printf("Enter the number of the unit you want to convert from:\n");
        for (int i = 0; i < num_units; i++) {
            printf("%d. %s\n", i+1, units[i].name);
        }
        scanf("%d", &choice);
        printf("Enter the value you want to convert: ");
        scanf("%f", &value);
        printf("Enter the unit you want to convert to:\n");
        scanf("%s", unit_name);

        for (int i = 0; i < num_units; i++) {
            if (strcmp(unit_name, units[i].name) == 0) {
                result = value * units[i].factor;
                printf("%f %s = %f %s\n", value, unit_name, result, units[i].name);
                break;
            }
        }

    } while (choice!= 0);

    return 0;
}