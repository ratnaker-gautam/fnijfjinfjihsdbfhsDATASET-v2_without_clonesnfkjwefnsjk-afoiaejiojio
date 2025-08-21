//Gemma-7B DATASET v1.0 Category: Temperature Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TEMPERATURE 500

typedef struct Temperature
{
    double value;
    char unit;
} Temperature;

Temperature convert_temperature(Temperature t, char target_unit)
{
    Temperature result;

    switch (t.unit)
    {
        case 'C':
            result.value = t.value;
            result.unit = target_unit;
            break;
        case 'F':
            result.value = (t.value - 32) * 5 / 9;
            result.unit = target_unit;
            break;
        case 'K':
            result.value = t.value + 273.15;
            result.unit = target_unit;
            break;
        default:
            result.value = -1;
            result.unit = 'E';
    }

    return result;
}

int main()
{
    Temperature t;
    t.value = 20;
    t.unit = 'C';

    Temperature converted_t = convert_temperature(t, 'F');

    printf("Converted temperature: %.2lf %s\n", converted_t.value, converted_t.unit);

    return 0;
}