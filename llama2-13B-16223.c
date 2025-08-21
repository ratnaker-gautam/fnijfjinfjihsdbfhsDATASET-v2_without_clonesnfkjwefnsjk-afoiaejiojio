//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

typedef struct {
    char name[20];
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"Second", 1.0},
    {"Minute", 60.0},
    {"Hour", 3600.0},
    {"Day", 86400.0},
    {"Week", 604800.0},
    {"Month", 2419200.0},
    {"Year", 31536000.0},
};

int main() {
    int i, j;
    double value;
    char input[50];
    char output[50];

    srand(time(NULL));  // generate some random inputs
    for (i = 0; i < MAX_CONVERSIONS; i++) {
        // generate a random unit to convert from
        int from_unit = rand() % MAX_UNITS;
        // generate a random value to convert
        value = (double)rand() / RAND_MAX;
        // convert the value to the random unit
        value = value * units[from_unit].value / units[from_unit].value;
        // print the original value and the converted value
        printf("Original value: %f %s\n", value, units[from_unit].name);
        printf("Converted value: %f %s\n", value, units[from_unit].name);

        // ask the user for a unit to convert to
        printf("Enter a unit to convert to (type 'q' to quit): ");
        fgets(input, 50, stdin);
        input[strcspn(input, "\n")] = 0;  // trim the newline
        if (strcmp(input, "q") == 0) break;  // quit if "q" is entered

        // find the unit in the list
        for (j = 0; j < MAX_UNITS; j++)
            if (strcmp(units[j].name, input) == 0) break;

        // convert the value to the selected unit
        value = value * units[j].value / units[from_unit].value;
        printf("Converted value: %f %s\n", value, units[j].name);
    }

    return 0;
}