//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNITS 10

typedef struct {
    char *name;
    double factor;
} Unit;

int main() {
    Unit units[MAX_UNITS];
    int num_units = 0;
    char input[100];
    char *token;

    // Initialize units
    units[num_units++] = (Unit) {"m", 1.0};
    units[num_units++] = (Unit) {"cm", 0.01};
    units[num_units++] = (Unit) {"mm", 0.001};
    units[num_units++] = (Unit) {"in", 0.393701};
    units[num_units++] = (Unit) {"ft", 3.28084};
    units[num_units++] = (Unit) {"yd", 1.09361};
    units[num_units++] = (Unit) {"mi", 160934.4};
    units[num_units++] = (Unit) {"kg", 1.0};
    units[num_units++] = (Unit) {"g", 0.001};
    units[num_units++] = (Unit) {"lb", 0.453592};

    // Get input from user
    printf("Enter a value to convert: ");
    fgets(input, sizeof(input), stdin);

    // Convert input to uppercase
    for (int i = 0; input[i]!= '\0'; i++) {
        input[i] = toupper(input[i]);
    }

    // Parse input for units
    token = strtok(input, " ");
    while (token!= NULL) {
        for (int i = 0; i < num_units; i++) {
            if (strcmp(token, units[i].name) == 0) {
                printf("Value converted to %s: %.2f\n", units[i].name, (double)atof(input) * units[i].factor);
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return 0;
}