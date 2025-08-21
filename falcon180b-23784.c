//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 10
#define MAX_STR_LEN 50

typedef struct {
    char name[MAX_STR_LEN];
    double factor;
} unit;

unit units[MAX_UNITS] = {
    {"m", 1.0},
    {"km", 1000.0},
    {"cm", 0.01},
    {"mm", 0.001},
    {"in", 0.0254},
    {"ft", 0.3048},
    {"yd", 0.9144},
    {"mi", 160934.4},
    {"l", 1.0},
    {"gal", 3.78541}
};

int num_units = sizeof(units) / sizeof(unit);

void print_units(void) {
    printf("Supported units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("%s (%s)\n", units[i].name, units[i].name);
    }
}

int get_unit_index(char *name) {
    for (int i = 0; i < num_units; i++) {
        if (strcmp(name, units[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

double convert(double value, int from_unit_index, int to_unit_index) {
    return value * units[to_unit_index].factor / units[from_unit_index].factor;
}

int main() {
    print_units();
    char input[MAX_STR_LEN];
    int from_unit_index, to_unit_index;
    double value;
    while (1) {
        printf("Enter value to convert: ");
        scanf("%lf", &value);
        printf("Enter input unit: ");
        scanf(" %s", input);
        from_unit_index = get_unit_index(input);
        if (from_unit_index == -1) {
            printf("Invalid input unit.\n");
            continue;
        }
        printf("Enter output unit: ");
        scanf(" %s", input);
        to_unit_index = get_unit_index(input);
        if (to_unit_index == -1) {
            printf("Invalid output unit.\n");
            continue;
        }
        double result = convert(value, from_unit_index, to_unit_index);
        printf("Result: %.2lf %s = %.2lf %s\n", value, input, result, units[to_unit_index].name);
    }
    return 0;
}