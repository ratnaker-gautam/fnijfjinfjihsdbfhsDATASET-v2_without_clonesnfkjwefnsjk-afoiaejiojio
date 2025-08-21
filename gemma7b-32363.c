//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

void convert_units(float value, char from_unit, char to_unit) {
    float conversion_factor;

    switch (from_unit) {
        case 'm':
            conversion_factor = 1000;
            break;
        case 'kg':
            conversion_factor = 1000;
            break;
        case 'L':
            conversion_factor = 1000;
            break;
        case 'g':
            conversion_factor = 1000;
            break;
        case 'a':
            conversion_factor = 3600;
            break;
        default:
            printf("Invalid unit conversion.\n");
            exit(1);
    }

    switch (to_unit) {
        case 'm':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'kg':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'L':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'g':
            conversion_factor = 1 / conversion_factor;
            break;
        case 'a':
            conversion_factor = 1 / conversion_factor * 3600;
            break;
        default:
            printf("Invalid unit conversion.\n");
            exit(1);
    }

    value *= conversion_factor;

    printf("%f %s converted to %f %s is %f.\n", value, from_unit, to_unit, conversion_factor, value * conversion_factor);
}

int main() {
    convert_units(10, 'kg', 'g');
    convert_units(20, 'm', 'L');
    convert_units(30, 'a', 'm');

    return 0;
}