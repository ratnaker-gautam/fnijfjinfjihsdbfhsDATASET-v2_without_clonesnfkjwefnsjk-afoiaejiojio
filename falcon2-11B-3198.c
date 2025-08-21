//Falcon2-11B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double convert(double value, char from_unit[], char to_unit[]) {
    double multiplier = 1.0;
    if (strcmp(from_unit, "kg") == 0) {
        if (strcmp(to_unit, "g") == 0) {
            multiplier = 1000.0;
        } else if (strcmp(to_unit, "lb") == 0) {
            multiplier = 2.20462;
        } else if (strcmp(to_unit, "oz") == 0) {
            multiplier = 35.274;
        } else if (strcmp(to_unit, "ton") == 0) {
            multiplier = 1000.0;
        } else if (strcmp(to_unit, "short_ton") == 0) {
            multiplier = 907.18474;
        } else if (strcmp(to_unit, "slug") == 0) {
            multiplier = 1.0;
        }
    } else if (strcmp(from_unit, "m") == 0) {
        if (strcmp(to_unit, "ft") == 0) {
            multiplier = 3.28084;
        } else if (strcmp(to_unit, "in") == 0) {
            multiplier = 39.3701;
        } else if (strcmp(to_unit, "yd") == 0) {
            multiplier = 1.09361;
        } else if (strcmp(to_unit, "nm") == 0) {
            multiplier = 0.0009144;
        } else if (strcmp(to_unit, "mi") == 0) {
            multiplier = 0.000621371;
        } else if (strcmp(to_unit, "km") == 0) {
            multiplier = 0.0001;
        } else if (strcmp(to_unit, "cm") == 0) {
            multiplier = 0.01;
        } else if (strcmp(to_unit, "mm") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "dm") == 0) {
            multiplier = 0.1;
        } else if (strcmp(to_unit, "um") == 0) {
            multiplier = 10000;
        } else if (strcmp(to_unit, "pc") == 0) {
            multiplier = 39.3701;
        } else if (strcmp(to_unit, "in") == 0) {
            multiplier = 1.0;
        } else if (strcmp(to_unit, "yd") == 0) {
            multiplier = 1.09361;
        } else if (strcmp(to_unit, "nm") == 0) {
            multiplier = 0.0009144;
        } else if (strcmp(to_unit, "mi") == 0) {
            multiplier = 0.000621371;
        } else if (strcmp(to_unit, "km") == 0) {
            multiplier = 0.0001;
        } else if (strcmp(to_unit, "cm") == 0) {
            multiplier = 0.01;
        } else if (strcmp(to_unit, "mm") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "dm") == 0) {
            multiplier = 0.1;
        } else if (strcmp(to_unit, "um") == 0) {
            multiplier = 10000;
        } else if (strcmp(to_unit, "pc") == 0) {
            multiplier = 39.3701;
        } else if (strcmp(to_unit, "m") == 0) {
            multiplier = 1.0;
        } else if (strcmp(to_unit, "ft") == 0) {
            multiplier = 0.3048;
        } else if (strcmp(to_unit, "in") == 0) {
            multiplier = 0.0833;
        } else if (strcmp(to_unit, "yd") == 0) {
            multiplier = 1.094;
        } else if (strcmp(to_unit, "nm") == 0) {
            multiplier = 0.0000254;
        } else if (strcmp(to_unit, "mi") == 0) {
            multiplier = 0.0000268;
        } else if (strcmp(to_unit, "km") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "cm") == 0) {
            multiplier = 0.01;
        } else if (strcmp(to_unit, "mm") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "dm") == 0) {
            multiplier = 0.1;
        } else if (strcmp(to_unit, "um") == 0) {
            multiplier = 10000;
        } else if (strcmp(to_unit, "pc") == 0) {
            multiplier = 39.3701;
        } else if (strcmp(to_unit, "in") == 0) {
            multiplier = 1.0;
        } else if (strcmp(to_unit, "yd") == 0) {
            multiplier = 1.094;
        } else if (strcmp(to_unit, "nm") == 0) {
            multiplier = 0.0000254;
        } else if (strcmp(to_unit, "mi") == 0) {
            multiplier = 0.0000268;
        } else if (strcmp(to_unit, "km") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "cm") == 0) {
            multiplier = 0.01;
        } else if (strcmp(to_unit, "mm") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "dm") == 0) {
            multiplier = 0.1;
        } else if (strcmp(to_unit, "um") == 0) {
            multiplier = 10000;
        } else if (strcmp(to_unit, "pc") == 0) {
            multiplier = 39.3701;
        } else if (strcmp(to_unit, "m") == 0) {
            multiplier = 1.0;
        } else if (strcmp(to_unit, "ft") == 0) {
            multiplier = 0.3048;
        } else if (strcmp(to_unit, "in") == 0) {
            multiplier = 0.0833;
        } else if (strcmp(to_unit, "yd") == 0) {
            multiplier = 1.094;
        } else if (strcmp(to_unit, "nm") == 0) {
            multiplier = 0.0000254;
        } else if (strcmp(to_unit, "mi") == 0) {
            multiplier = 0.0000268;
        } else if (strcmp(to_unit, "km") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "cm") == 0) {
            multiplier = 0.01;
        } else if (strcmp(to_unit, "mm") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "dm") == 0) {
            multiplier = 0.1;
        } else if (strcmp(to_unit, "um") == 0) {
            multiplier = 10000;
        } else if (strcmp(to_unit, "pc") == 0) {
            multiplier = 39.3701;
        } else if (strcmp(to_unit, "in") == 0) {
            multiplier = 1.0;
        } else if (strcmp(to_unit, "yd") == 0) {
            multiplier = 1.094;
        } else if (strcmp(to_unit, "nm") == 0) {
            multiplier = 0.0000254;
        } else if (strcmp(to_unit, "mi") == 0) {
            multiplier = 0.0000268;
        } else if (strcmp(to_unit, "km") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "cm") == 0) {
            multiplier = 0.01;
        } else if (strcmp(to_unit, "mm") == 0) {
            multiplier = 0.001;
        } else if (strcmp(to_unit, "dm") == 0) {
            multiplier = 0.1;
        } else if (strcmp(to_unit, "um") == 0) {
            multiplier = 10000;
        } else if (strcmp(to_unit, "pc") == 0) {
            multiplier = 39.3701;
        } else {
            printf("Invalid unit: %s\n", to_unit);
            exit(1);
        }
        return value * multiplier;
    } else {
        printf("Invalid unit: %s\n", from_unit);
        exit(1);
    }
}

int main() {
    double value = 1000.0;
    char from_unit[] = "m";
    char to_unit[] = "ft";

    printf("From: %s\n", from_unit);
    printf("To: %s\n", to_unit);
    printf("Value: %.2f\n", convert(value, from_unit, to_unit));

    return 0;
}