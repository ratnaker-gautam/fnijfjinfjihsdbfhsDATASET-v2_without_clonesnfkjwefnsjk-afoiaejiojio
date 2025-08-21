//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONVERTERS 100

typedef struct {
    char *name;
    double (*convert)(double);
} Converter;

Converter converters[MAX_CONVERTERS];
int num_converters;

void register_converter(char *name, double (*convert)(double)) {
    if (num_converters >= MAX_CONVERTERS) {
        fprintf(stderr, "Error: too many converters\n");
        exit(1);
    }
    converters[num_converters].name = name;
    converters[num_converters].convert = convert;
    num_converters++;
}

double convert_length(double value) {
    return value * 0.3048;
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

int main() {
    register_converter("length", convert_length);
    register_converter("weight", convert_weight);
    register_converter("volume", convert_volume);
    register_converter("temperature", convert_temperature);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }
        Converter *converter = NULL;
        for (int i = 0; i < num_converters; i++) {
            if (strcmp(converters[i].name, token) == 0) {
                converter = &converters[i];
                break;
            }
        }
        if (converter == NULL) {
            fprintf(stderr, "Error: unknown converter '%s'\n", token);
            continue;
        }
        double value;
        if (sscanf(input, "%s %lf", token, &value)!= 2) {
            fprintf(stderr, "Error: invalid input format\n");
            continue;
        }
        double result = converter->convert(value);
        printf("%s %.2lf %s = %.2lf %s\n", token, value, converter->name, result, converter->name);
    }

    return 0;
}