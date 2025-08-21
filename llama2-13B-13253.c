//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159

struct unit {
    char name[10];
    double value;
};

struct unit units[] = {
    {"inch", 2.54},
    {"foot", 12},
    {"yard", 36},
    {"mile", 5280},
    {"centimeter", 0.01},
    {"meter", 100},
    {"kilometer", 100000},
    {"gram", 0.001},
    {"kilogram", 1000},
    {"ounce", 0.02835},
    {"pound", 453.592},
    {"ton", 2000},
    {"degree_celsius", 0.01},
    {"degree_fahrenheit", 1.8 * 0.01},
    {"radian", 0.01745329},
    {"mile_per_hour", 0.00067109},
    {"meter_per_second", 0.036},
    {"second", 1},
};

int main() {
    int choice;
    double value;
    char unit_name[10];

    printf("Welcome to the Unit Converter!\n");

    do {
        printf("Choose a unit to convert: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[0].value, units[0].name);
                break;
            case 2:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[1].value, units[1].name);
                break;
            case 3:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[2].value, units[2].name);
                break;
            case 4:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[3].value, units[3].name);
                break;
            case 5:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[4].value, units[4].name);
                break;
            case 6:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[5].value, units[5].name);
                break;
            case 7:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[6].value, units[6].name);
                break;
            case 8:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[7].value, units[7].name);
                break;
            case 9:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[8].value, units[8].name);
                break;
            case 10:
                printf("Enter a value: ");
                scanf("%lf", &value);
                convert_unit(value, units[9].value, units[9].name);
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    } while (1);

    return 0;
}

void convert_unit(double value, double from_value, char* from_name) {
    double to_value = value * (1 / from_value);
    char to_name[10];

    sprintf(to_name, "%s (%g)", from_name, to_value);

    printf("Result: %g %s\n", to_value, to_name);
}