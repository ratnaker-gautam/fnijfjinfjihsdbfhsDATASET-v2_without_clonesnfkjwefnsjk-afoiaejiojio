//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    double factor;
} Unit;

Unit units[] = {
    {"m", 1.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000.0},
    {"in", 0.0254},
    {"ft", 0.3048},
    {"yd", 0.9144},
    {"mi", 160934.4},
    {"kg", 1.0},
    {"g", 0.001},
    {"lb", 0.453592},
    {"oz", 0.0283495},
    {"l", 1.0},
    {"ml", 0.001},
    {"fl oz", 0.0295735},
    {"gal", 3.78541},
    {"c", 1.0},
    {"f", 1.8},
    {"k", -273.15},
};

int num_units = sizeof(units) / sizeof(Unit);

int tokenize(char *str, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(str, " ");
    while (token!= NULL && count < max_tokens) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, " ");
    }
    tokens[count] = NULL;
    return count;
}

int parse_unit(char *unit_name, Unit *units, int num_units) {
    for (int i = 0; i < num_units; i++) {
        if (strcmp(unit_name, units[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

double convert(double value, int from_unit, int to_unit) {
    return value * units[from_unit].factor / units[to_unit].factor;
}

void print_units(Unit *units, int num_units) {
    printf("Supported units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("%s\n", units[i].name);
    }
}

int main() {
    char input[1024];
    char *tokens[MAX_TOKENS];
    int num_tokens;
    int from_unit, to_unit;

    printf("Enter a value to convert:\n");
    fgets(input, sizeof(input), stdin);
    num_tokens = tokenize(input, tokens, MAX_TOKENS);

    if (num_tokens < 3) {
        printf("Invalid input.\n");
        return 1;
    }

    from_unit = parse_unit(tokens[1], units, num_units);
    to_unit = parse_unit(tokens[2], units, num_units);

    if (from_unit == -1 || to_unit == -1) {
        printf("Invalid units.\n");
        return 1;
    }

    double value = strtod(tokens[0], NULL);
    double result = convert(value, from_unit, to_unit);

    printf("%.2f %s = %.2f %s\n", value, units[from_unit].name, result, units[to_unit].name);

    return 0;
}