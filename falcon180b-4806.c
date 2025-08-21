//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LINE 1000
#define DELIM " "

typedef struct {
    char *name;
    double (*convert)(double);
} Unit;

double celsius_to_fahrenheit(double c) {
    return (c * 9 / 5) + 32;
}

double celsius_to_kelvin(double c) {
    return c + 273.15;
}

double fahrenheit_to_celsius(double f) {
    return (f - 32) * 5 / 9;
}

double fahrenheit_to_kelvin(double f) {
    return (f + 459.67) * 5 / 9;
}

double kelvin_to_celsius(double k) {
    return k - 273.15;
}

double kelvin_to_fahrenheit(double k) {
    return (k - 273.15) * 9 / 5 + 32;
}

Unit *get_unit(char *name) {
    static Unit units[] = {{"Celsius", &celsius_to_fahrenheit},
                         {"Fahrenheit", &fahrenheit_to_celsius},
                         {"Kelvin", &kelvin_to_celsius}};

    for (int i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
        if (strcmp(units[i].name, name) == 0) {
            return &units[i];
        }
    }

    return NULL;
}

int main() {
    char input[MAX_LINE];
    while (fgets(input, MAX_LINE, stdin)!= NULL) {
        char *token = strtok(input, DELIM);
        if (token == NULL) {
            continue;
        }

        Unit *unit = get_unit(token);
        if (unit == NULL) {
            printf("Invalid unit: %s\n", token);
            continue;
        }

        double value;
        sscanf(input, "%s %lf", token, &value);

        double result = unit->convert(value);
        printf("%.2lf %s = %.2lf %s\n", value, unit->name, result, get_unit(unit->name)->name);
    }

    return 0;
}