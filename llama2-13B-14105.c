//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

struct unit {
    char name[20];
    double factor;
};

int main() {
    struct unit units[MAX_UNITS] = {
        {"foot", 0.3048},
        {"inch", 0.0254},
        {"yard", 0.9144},
        {"mile", 1609.344},
        {"kilogram", 0.001},
        {"gram", 0.001},
        {"pound", 0.453592},
        {"ounce", 0.0283495},
        {"ton", 1000},
        {"metric", 1}
    };

    int num_conversions = 0;
    double input_value = 0;
    char input_unit[20];

    while (num_conversions < MAX_CONVERSIONS) {
        printf("Enter a value and a unit (e.g. '5 apples' or '2.5 inches'): ");
        fgets(input_unit, 20, stdin);

        // Tokenize the input unit
        char *token = strtok(input_unit, " ");
        if (token == NULL) {
            break;
        }

        // Get the unit name and factor
        strcpy(input_unit, token);
        for (int i = 0; i < MAX_UNITS; i++) {
            if (strcmp(units[i].name, input_unit) == 0) {
                input_value = units[i].factor * input_value;
                break;
            }
        }

        // Perform the conversion
        if (input_value != 0) {
            printf("Converted to %s: %f\n", input_unit, input_value);
            num_conversions++;
        }
    }

    return 0;
}