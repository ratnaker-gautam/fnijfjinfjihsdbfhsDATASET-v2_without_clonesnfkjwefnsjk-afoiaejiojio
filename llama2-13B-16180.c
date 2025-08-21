//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

void convert_unit(float value, char *from_unit, char *to_unit) {
    if (strcmp(from_unit, "cm") == 0) {
        if (strcmp(to_unit, "m") == 0) {
            value *= 100;
        } else if (strcmp(to_unit, "km") == 0) {
            value *= 100000;
        } else if (strcmp(to_unit, "mm") == 0) {
            value *= 10;
        }
    } else if (strcmp(from_unit, "m") == 0) {
        if (strcmp(to_unit, "cm") == 0) {
            value /= 100;
        } else if (strcmp(to_unit, "km") == 0) {
            value /= 100000;
        } else if (strcmp(to_unit, "mm") == 0) {
            value /= 10;
        }
    } else if (strcmp(from_unit, "km") == 0) {
        if (strcmp(to_unit, "cm") == 0) {
            value /= 10000;
        } else if (strcmp(to_unit, "m") == 0) {
            value /= 1000;
        } else if (strcmp(to_unit, "mm") == 0) {
            value /= 1000;
        }
    } else if (strcmp(from_unit, "mm") == 0) {
        if (strcmp(to_unit, "cm") == 0) {
            value /= 10;
        } else if (strcmp(to_unit, "m") == 0) {
            value /= 100;
        } else if (strcmp(to_unit, "km") == 0) {
            value /= 10000;
        }
    }
    printf("%.2f %s = %.2f %s\n", value, from_unit, value, to_unit);
}

int main() {
    float value = 5.678;
    char from_unit[] = "cm";
    char to_unit[] = "m";

    srand(time(NULL));
    value += (float)rand() / (float)RAND_MAX * 0.1;

    convert_unit(value, from_unit, to_unit);
    convert_unit(value, to_unit, from_unit);

    return 0;
}