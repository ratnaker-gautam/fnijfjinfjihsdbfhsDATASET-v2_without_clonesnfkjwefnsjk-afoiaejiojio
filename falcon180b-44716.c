//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <stdbool.h>
#include <float.h>
#include <limits.h>
#include <complex.h>

#define UNIT_LENGTH 10

typedef struct {
    char *name;
    double factor;
} unit;

unit units[] = {
    {"m", 1}, {"cm", 0.01}, {"mm", 0.001}, {"km", 1000},
    {"in", 0.0254}, {"ft", 0.3048}, {"yd", 0.9144}, {"mi", 160934.4},
    {"kg", 1}, {"g", 0.001}, {"lb", 0.453592}, {"oz", 0.0283495},
    {"l", 1}, {"ml", 0.001}, {"gal", 3.78541}, {"fl oz", 0.0295735},
    {"C", 1}, {"F", 1.8}, {"K", 1}
};

int main() {
    int choice;
    char input[UNIT_LENGTH];
    char unit_type[UNIT_LENGTH];
    double value, result;

    printf("Unit Converter\n");
    printf("Enter the unit type you want to convert from (e.g. m, kg, C): ");
    scanf("%s", input);
    strcpy(unit_type, input);

    printf("\nEnter the value you want to convert: ");
    scanf("%lf", &value);

    printf("\nEnter the unit type you want to convert to (e.g. cm, lb, K): ");
    scanf("%s", input);

    choice = -1;
    for (int i = 0; i < sizeof(units) / sizeof(unit); i++) {
        if (!strcmp(units[i].name, input)) {
            choice = i;
            break;
        }
    }

    if (choice == -1) {
        printf("\nInvalid unit type.");
        return 1;
    }

    result = value * units[choice].factor;

    printf("\n%lf %s = %lf %s\n", value, units[choice].name, result, input);

    return 0;
}