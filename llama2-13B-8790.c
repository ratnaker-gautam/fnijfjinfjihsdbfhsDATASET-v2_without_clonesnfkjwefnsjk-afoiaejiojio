//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <unistd.h>

#define MAX_UNITS 10
#define MAX_CONVERT 5

struct unit {
    const char *name;
    double factor;
};

static struct unit units[MAX_UNITS] = {
    {"", 1.0},
    {"inch", 2.54},
    {"foot", 12.0},
    {"yard", 36.0},
    {"mile", 1760.0},
    {"kilogram", 0.001},
    {"gram", 0.001},
    {"ounce", 0.02834},
    {"pound", 0.453592},
    {"ton", 1000.0}
};

static int convert_unit(const char *from_unit, const char *to_unit) {
    int i = 0;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, from_unit) == 0) break;
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", from_unit);
        return -1;
    }
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, to_unit) == 0) break;
    }
    if (i == MAX_UNITS) {
        printf("Invalid unit: %s\n", to_unit);
        return -1;
    }
    return units[i].factor * (double)convert_unit(from_unit, units[i].name);
}

int main() {
    double value = 5.5;
    char from_unit[20];
    char to_unit[20];

    printf("Enter a value and a unit (e.g. 5.5 inches): ");
    fgets(from_unit, 20, stdin);
    from_unit[strcspn(from_unit, "\n")] = 0; // remove newline

    printf("Enter a target unit (e.g. inches, feet, yards, etc.): ");
    fgets(to_unit, 20, stdin);
    to_unit[strcspn(to_unit, "\n")] = 0; // remove newline

    value = convert_unit(from_unit, to_unit);

    printf("Value in target unit: %f\n", value);

    return 0;
}