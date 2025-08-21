//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 100

typedef struct {
    char name[20];
    double factor;
} Unit;

int main() {
    int num_units = 0;
    Unit units[MAX_UNITS];
    char input_unit[20];
    char output_unit[20];
    double input_value;
    double output_value;
    char choice;

    // Initialize default units
    strcpy(units[num_units].name, "meter");
    units[num_units].factor = 1.0;
    num_units++;

    strcpy(units[num_units].name, "kilogram");
    units[num_units].factor = 1.0;
    num_units++;

    strcpy(units[num_units].name, "second");
    units[num_units].factor = 1.0;
    num_units++;

    strcpy(units[num_units].name, "ampere");
    units[num_units].factor = 1.0;
    num_units++;

    strcpy(units[num_units].name, "kelvin");
    units[num_units].factor = 1.0;
    num_units++;

    strcpy(units[num_units].name, "mole");
    units[num_units].factor = 1.0;
    num_units++;

    strcpy(units[num_units].name, "candela");
    units[num_units].factor = 1.0;
    num_units++;

    // Prompt user to enter units
    printf("Enter the input unit: ");
    scanf("%s", input_unit);

    // Prompt user to enter input value
    printf("Enter the input value: ");
    scanf("%lf", &input_value);

    // Prompt user to enter output unit
    printf("Enter the output unit: ");
    scanf("%s", output_unit);

    // Convert input value to output value
    for (int i = 0; i < num_units; i++) {
        if (strcmp(units[i].name, input_unit) == 0) {
            for (int j = 0; j < num_units; j++) {
                if (strcmp(units[j].name, output_unit) == 0) {
                    output_value = input_value * units[j].factor;
                    printf("%.2lf %s = %.2lf %s\n", input_value, input_unit, output_value, output_unit);
                    break;
                }
            }
        }
    }

    // Prompt user to continue or exit
    printf("Do you want to continue? (y/n) ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        main();
    } else {
        exit(0);
    }

    return 0;
}