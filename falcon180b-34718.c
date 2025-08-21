//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

typedef struct {
    char *name;
    double (*func)(double);
} Converter;

double length_converter(double value) {
    return value * 0.3048;
}

double weight_converter(double value) {
    return value * 0.453592;
}

double temperature_converter(double value) {
    return (value - 32) * 5.0 / 9.0;
}

Converter converters[] = {
    {"length", length_converter},
    {"weight", weight_converter},
    {"temperature", temperature_converter}
};

int main() {
    int num_converters = sizeof(converters) / sizeof(Converter);
    char input_buffer[1024];
    char *token;
    double value;

    printf("Enter a value to convert:\n");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    token = strtok(input_buffer, " ");
    if (token == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    for (int i = 0; i < num_converters; i++) {
        if (strcmp(token, converters[i].name) == 0) {
            value = atof(strtok(NULL, " "));
            printf("%.2f %s = %.2f %s\n", value, token, converters[i].func(value), converters[i].name);
            return 0;
        }
    }

    printf("Invalid unit.\n");
    return 1;
}