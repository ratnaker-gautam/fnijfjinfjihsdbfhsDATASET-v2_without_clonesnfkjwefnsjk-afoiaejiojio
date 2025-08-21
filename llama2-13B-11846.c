//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 10
#define MAX_CONVERTIONS 5

typedef struct {
    char *name;
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"m", 1},
    {"cm", 0.01},
    {"mm", 0.001},
    {"km", 1000},
    {"mi", 1609.34},
    {"yd", 0.9144},
    {"ft", 1},
    {"in", 0.0254},
    {"pt", 0.0007854},
    {"deg", 0.01745329}
};

void add_unit(char *name, double value) {
    int i;
    for (i = 0; i < MAX_UNITS; i++) {
        if (strcmp(units[i].name, name) == 0) {
            units[i].value = value;
            return;
        }
    }
    printf("Error: Unknown unit %s\n", name);
}

void convert_units(unit_t *dest, int src_unit_index, int dest_unit_index) {
    double value = units[src_unit_index].value;
    double factor = units[dest_unit_index].value / units[src_unit_index].value;
    dest[0].value = value * factor;
}

int main() {
    int i, j, k;
    unit_t src, dest;

    // Example usage:
    add_unit("m", 10);
    add_unit("cm", 20);
    add_unit("mm", 30);
    add_unit("km", 40);
    add_unit("mi", 50);
    add_unit("yd", 60);
    add_unit("ft", 70);
    add_unit("in", 80);
    add_unit("pt", 90);
    add_unit("deg", 100);

    // Convert units:
    convert_units(&dest, 0, 2); // Convert 10 m to cm
    printf("10 m = %f cm\n", dest.value);

    convert_units(&dest, 1, 4); // Convert 20 cm to km
    printf("20 cm = %f km\n", dest.value);

    convert_units(&dest, 2, 3); // Convert 30 mm to m
    printf("30 mm = %f m\n", dest.value);

    convert_units(&dest, 4, 5); // Convert 40 km to mi
    printf("40 km = %f mi\n", dest.value);

    convert_units(&dest, 5, 6); // Convert 60 yd to ft
    printf("60 yd = %f ft\n", dest.value);

    convert_units(&dest, 6, 7); // Convert 70 ft to in
    printf("70 ft = %f in\n", dest.value);

    convert_units(&dest, 7, 8); // Convert 80 in to pt
    printf("80 in = %f pt\n", dest.value);

    convert_units(&dest, 8, 9); // Convert 90 pt to deg
    printf("90 pt = %f deg\n", dest.value);

    return 0;
}