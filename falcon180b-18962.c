//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONVERSIONS 10
#define MAX_UNITS_PER_CONVERSION 3

typedef struct {
    char *from_unit;
    char *to_unit;
    double conversion_factor;
} Conversion;

int main() {
    char input[100];
    Conversion conversions[MAX_CONVERSIONS];
    int num_conversions = 0;

    printf("Enter a unit conversion (e.g. '1 meter = 3.28 feet'):\n");
    fgets(input, sizeof(input), stdin);

    // Parse input and add conversions to array
    char *token = strtok(input, " =\n");
    while (token!= NULL) {
        if (num_conversions >= MAX_CONVERSIONS) {
            printf("Maximum number of conversions reached.\n");
            break;
        }

        Conversion conv;
        strcpy(conv.from_unit, token);
        token = strtok(NULL, " =\n");
        if (token == NULL) {
            printf("Invalid input.\n");
            break;
        }
        strcpy(conv.to_unit, token);
        token = strtok(NULL, " =\n");
        if (token == NULL) {
            printf("Invalid input.\n");
            break;
        }
        conv.conversion_factor = atof(token);

        conversions[num_conversions++] = conv;

        token = strtok(NULL, " =\n");
    }

    printf("\nEnter a value to convert:\n");
    fgets(input, sizeof(input), stdin);

    // Parse input value and units
    char *value_str = strtok(input, " ");
    char *units_str = strtok(NULL, " ");

    if (value_str == NULL || units_str == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    // Convert value to numeric representation
    double value = atof(value_str);

    // Find matching conversion
    Conversion *match = NULL;
    for (int i = 0; i < num_conversions; i++) {
        if (strcmp(units_str, conversions[i].from_unit) == 0) {
            match = &conversions[i];
            break;
        }
    }

    if (match == NULL) {
        printf("No conversion found for units '%s'.\n", units_str);
        return 1;
    }

    // Perform conversion
    double result = value * match->conversion_factor;

    // Print result
    printf("%.2f %s = %.2f %s\n", value, units_str, result, match->to_unit);

    return 0;
}