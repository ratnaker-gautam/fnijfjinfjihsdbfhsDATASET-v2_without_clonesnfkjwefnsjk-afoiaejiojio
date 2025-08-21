//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_UNITS 10
#define MAX_CONVERTERS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double (*convert)(double);
} converter_t;

converter_t converters[MAX_CONVERTERS];
int num_converters;

void add_converter(char* name, double (*convert)(double)) {
    if (num_converters >= MAX_CONVERTERS) {
        printf("Error: Too many converters.\n");
        return;
    }

    strncpy(converters[num_converters].name, name, MAX_NAME_LENGTH);
    converters[num_converters].convert = convert;
    num_converters++;
}

double convert_length(double value) {
    return value * 2.54;
}

double convert_weight(double value) {
    return value * 0.453592;
}

double convert_volume(double value) {
    return value * 3.78541;
}

double convert_temperature(double value) {
    return (value - 32) / 1.8;
}

double convert_time(double value) {
    return value / 60;
}

int main() {
    add_converter("cm", convert_length);
    add_converter("kg", convert_weight);
    add_converter("l", convert_volume);
    add_converter("F", convert_temperature);
    add_converter("s", convert_time);

    char input[100];
    while (1) {
        printf("Enter a value to convert: ");
        scanf("%s", input);

        int i;
        for (i = 0; i < num_converters; i++) {
            if (strcmp(input, converters[i].name) == 0) {
                double result = converters[i].convert(atof(input));
                printf("%.2f %s = %.2f %s\n", atof(input), converters[i].name, result, converters[i].name);
                break;
            }
        }

        if (i == num_converters) {
            printf("Invalid unit.\n");
        }
    }

    return 0;
}