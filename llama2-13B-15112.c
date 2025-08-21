//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

typedef struct {
    const char *name;
    double factor;
} unit_t;

static unit_t units[] = {
    {"cm", 1.0},
    {"m", 10.0},
    {"km", 100.0},
    {"mm", 0.1},
    {"in", 2.54},
    {"ft", 12.0},
    {"yd", 36.0},
    {"mi", 1609.344},
    {"pt", 0.02831685},
    {"px", 0.000001}
};

static int conversion_table[MAX_CONVERSIONS][MAX_UNITS] = {
    {0, 1, 2, 3, 4, 5}, // length
    {0, 1, 2, 3, 4, 5}, // weight
    {0, 1, 2, 3, 4, 5}, // temperature
    {0, 1, 2, 3, 4, 5}  // volume
};

int main() {
    int unit_count = 0;
    double value = 0;
    char input[100];
    char output[100];

    printf("Welcome to the Unit Converter! \n");

    while (1) {
        printf("Enter a value: ");
        fgets(input, 100, stdin);

        // Parse the input and determine the unit type
        for (int i = 0; i < MAX_UNITS; i++) {
            if (strstr(input, units[i].name) != NULL) {
                unit_count = i;
                break;
            }
        }

        // Convert the value to the requested unit
        value = conversion_table[unit_count][0] * value / units[unit_count].factor;

        // Print the output
        sprintf(output, "%.2f %s", value, units[unit_count].name);
        printf("%s is %s\n", input, output);
    }

    return 0;
}