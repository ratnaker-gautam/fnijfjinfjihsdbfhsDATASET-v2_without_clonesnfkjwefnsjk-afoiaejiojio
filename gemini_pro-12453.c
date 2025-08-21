//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double (*convert)(double);
} temp_converter;

double celsius_to_fahrenheit(double c) {
    return (c * 9 / 5) + 32;
}

double fahrenheit_to_celsius(double f) {
    return (f - 32) * 5 / 9;
}

double kelvin_to_fahrenheit(double k) {
    return (k - 273.15) * 9 / 5 + 32;
}

double fahrenheit_to_kelvin(double f) {
    return (f - 32) * 5 / 9 + 273.15;
}

double celsius_to_kelvin(double c) {
    return c + 273.15;
}

double kelvin_to_celsius(double k) {
    return k - 273.15;
}

temp_converter converters[] = {
    {"Celsius to Fahrenheit", celsius_to_fahrenheit},
    {"Fahrenheit to Celsius", fahrenheit_to_celsius},
    {"Kelvin to Fahrenheit", kelvin_to_fahrenheit},
    {"Fahrenheit to Kelvin", fahrenheit_to_kelvin},
    {"Celsius to Kelvin", celsius_to_kelvin},
    {"Kelvin to Celsius", kelvin_to_celsius}
};

int main() {
    char input[100];
    double value;

    printf("Enter a temperature value and the conversion type (e.g. 100 Celsius to Fahrenheit): ");
    fgets(input, sizeof(input), stdin);

    char *space = strchr(input, ' ');
    if (!space) {
        printf("Invalid input.\n");
        return 1;
    }

    *space = '\0';
    value = atof(input);

    char *type = space + 1;
    space = strchr(type, ' ');
    if (!space) {
        printf("Invalid input.\n");
        return 1;
    }

    *space = '\0';
    char *to = space + 1;

    int i;
    for (i = 0; i < sizeof(converters) / sizeof(temp_converter); i++) {
        if (strcmp(type, converters[i].name) == 0) {
            double result = converters[i].convert(value);
            printf("%f %s = %f %s\n", value, type, result, to);
            break;
        }
    }

    if (i == sizeof(converters) / sizeof(temp_converter)) {
        printf("Invalid conversion type.\n");
        return 1;
    }

    return 0;
}