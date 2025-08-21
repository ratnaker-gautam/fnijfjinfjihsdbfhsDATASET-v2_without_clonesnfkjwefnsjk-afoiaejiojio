//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CONVERSIONS 10
#define MAX_CONVERSION_LENGTH 10

typedef struct {
    char from[MAX_CONVERSION_LENGTH];
    char to[MAX_CONVERSION_LENGTH];
    double factor;
} Conversion;

int num_conversions = 0;
Conversion conversions[MAX_CONVERSIONS];

void add_conversion(char* from, char* to, double factor) {
    if (num_conversions >= MAX_CONVERSIONS) {
        printf("Error: Too many conversions defined.\n");
        exit(1);
    }

    strncpy(conversions[num_conversions].from, from, MAX_CONVERSION_LENGTH);
    strncpy(conversions[num_conversions].to, to, MAX_CONVERSION_LENGTH);
    conversions[num_conversions].factor = factor;

    num_conversions++;
}

int main() {
    add_conversion("m", "ft", 3.28084);
    add_conversion("ft", "m", 0.3048);
    add_conversion("kg", "lb", 2.20462);
    add_conversion("lb", "kg", 0.453592);
    add_conversion("l", "gal", 0.264172);
    add_conversion("gal", "l", 3.78541);
    add_conversion("c", "f", 1.8);
    add_conversion("f", "c", 0.555555);
    add_conversion("km", "mi", 0.621371);
    add_conversion("mi", "km", 1.60934);

    char input[MAX_CONVERSION_LENGTH];
    char output_unit[MAX_CONVERSION_LENGTH];
    double value, result;

    printf("Enter a value and the units you want to convert from and to:\n");
    printf("For example, '10 kg to lb'\n");
    scanf("%s %s to %s", input, output_unit, input);

    for (int i = 0; i < num_conversions; i++) {
        if (strcmp(conversions[i].from, input) == 0 && strcmp(conversions[i].to, output_unit) == 0) {
            value = atof(input);
            result = value * conversions[i].factor;
            printf("%s %s is %s %s\n", input, output_unit, input, result);
            return 0;
        }
    }

    printf("Invalid conversion.\n");
    return 1;
}