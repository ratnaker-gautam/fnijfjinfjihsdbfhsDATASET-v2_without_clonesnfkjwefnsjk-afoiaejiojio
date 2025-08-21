//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_UNITS 100
#define MAX_UNIT_NAME_LENGTH 20

typedef struct {
    char name[MAX_UNIT_NAME_LENGTH];
    double factor;
} unit;

int num_units = 0;
unit units[MAX_NUM_UNITS];

void add_unit(char* name, double factor) {
    strcpy(units[num_units].name, name);
    units[num_units].factor = factor;
    num_units++;
}

void print_units() {
    printf("Available units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("%s (%c)\n", units[i].name, (i + 97));
    }
}

int main() {
    add_unit("meter", 1.0);
    add_unit("centimeter", 0.01);
    add_unit("millimeter", 0.001);
    add_unit("kilogram", 1.0);
    add_unit("gram", 0.001);
    add_unit("second", 1.0);
    add_unit("minute", 60.0);
    add_unit("hour", 3600.0);
    add_unit("liter", 1.0);
    add_unit("milliliter", 0.001);

    print_units();

    char from_unit[MAX_UNIT_NAME_LENGTH];
    char to_unit[MAX_UNIT_NAME_LENGTH];
    double value;

    printf("Enter the value to convert: ");
    scanf("%lf", &value);

    printf("Enter the unit to convert from: ");
    scanf("%s", from_unit);

    printf("Enter the unit to convert to: ");
    scanf("%s", to_unit);

    for (int i = 0; i < num_units; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            for (int j = 0; j < num_units; j++) {
                if (strcmp(to_unit, units[j].name) == 0) {
                    printf("%lf %s = %lf %s\n", value, from_unit, value * units[i].factor / units[j].factor, to_unit);
                    break;
                }
            }
            break;
        }
    }

    return 0;
}