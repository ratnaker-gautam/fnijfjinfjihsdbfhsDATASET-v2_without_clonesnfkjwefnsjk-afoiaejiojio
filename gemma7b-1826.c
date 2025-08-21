//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: interoperable
#include <stdio.h>
#include <math.h>

double convert_temperature(double temperature, int unit_from, int unit_to);

int main()
{
    double temp = 20.0;
    int from_unit = 0;
    int to_unit = 2;

    convert_temperature(temp, from_unit, to_unit);

    printf("Converted temperature: %.2lf\n", temp);

    return 0;
}

double convert_temperature(double temperature, int unit_from, int unit_to)
{
    double conversion_factor = 1.0;

    switch (unit_from)
    {
        case 0: // Celsius
            break;
        case 1: // Fahrenheit
            conversion_factor = 1.8;
            temperature = (temperature - 32.0) * conversion_factor + 0.0;
            break;
        case 2: // Kelvin
            conversion_factor = 1.0;
            temperature = temperature + 273.15;
            break;
    }

    switch (unit_to)
    {
        case 0: // Celsius
            break;
        case 1: // Fahrenheit
            conversion_factor = 1.8;
            temperature = (temperature - 273.15) * conversion_factor + 32.0;
            break;
        case 2: // Kelvin
            conversion_factor = 1.0;
            temperature = temperature - 273.15;
            break;
    }

    return temperature;
}