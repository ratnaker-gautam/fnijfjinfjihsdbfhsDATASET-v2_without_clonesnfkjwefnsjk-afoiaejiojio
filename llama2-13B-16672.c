//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define UNIT_COUNT 10
#define UNIT_NAMES "temperature,length,weight,time,speed,area,volume,currency"

struct unit {
    const char *name;
    double factor;
};

static struct unit units[UNIT_COUNT] = {
    {"temperature", 0.01},
    {"length", 0.01},
    {"weight", 0.001},
    {"time", 3600},
    {"speed", 3.6},
    {"area", 0.0001},
    {"volume", 0.00001},
    {"currency", 1.0}
};

void convert(double value, const char *from_unit, const char *to_unit) {
    int i = 0;
    for (i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == UNIT_COUNT) {
        printf("Invalid from unit: %s\n", from_unit);
        return;
    }
    value *= units[i].factor;
    for (i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(to_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == UNIT_COUNT) {
        printf("Invalid to unit: %s\n", to_unit);
        return;
    }
    value /= units[i].factor;
    printf("Converted value: %f %s\n", value, to_unit);
}

int main() {
    double value = 10;
    char from_unit[] = "temperature";
    char to_unit[] = "length";

    convert(value, from_unit, to_unit);

    return 0;
}