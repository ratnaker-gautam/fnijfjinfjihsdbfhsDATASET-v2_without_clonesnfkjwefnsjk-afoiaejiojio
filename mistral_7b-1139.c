//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

typedef struct {
    double value;
    const char* unit;
} Unit;

const Unit units[] = {
    {1.0, "kilometers"},
    {39370.1, "inches"},
    {1.0, "square meters"},
    {107639.1, "square feet"},
    {273.15, "Celsius"},
    {32.0, "Fahrenheit"}
};

void print_unit(Unit unit) {
    printf("%.2f %s", unit.value, unit.unit);
}

void convert_length(Unit from, Unit to) {
    double factor = to.value / from.value;
    Unit result = {factor * from.value, to.unit};
    print_unit(result);
    printf(" is equal to\n");
    print_unit(from);
}

void convert_area(Unit from, Unit to) {
    double factor = to.value / from.value;
    Unit result = {factor * from.value * from.value, to.unit};
    print_unit(result);
    printf(" is equal to\n");
    print_unit(from);
    printf(" squared\n");
}

void convert_temperature(Unit from, Unit to) {
    double factor = (to.value - 32) * 5.0 / 9.0;
    Unit result = {from.value + factor, to.unit};
    print_unit(result);
    printf(" is equal to\n");
    print_unit(from);
    printf(" in ");
    print_unit(to);
}

int main() {
    srand(time(NULL));
    Unit a, b, c;

    a = units[rand() % (sizeof(units) / sizeof(Unit))];
    printf("Let's convert %s to a random unit:\n", a.unit);

    b = units[rand() % (sizeof(units) / sizeof(Unit))];
    if (strcmp(a.unit, "Celsius") == 0) {
        c = units[rand() % 2];
        convert_temperature(a, c);
    } else if (strcmp(a.unit, "square meters") == 0) {
        c = units[rand() % 2];
        convert_area(a, c);
    } else if (strcmp(a.unit, "kilometers") == 0) {
        c = units[rand() % 2];
        convert_length(a, c);
    } else {
        c = units[rand() % 2];
        convert_length(a, c);
    }

    return 0;
}