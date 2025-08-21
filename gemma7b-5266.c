//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: scientific
#include <stdio.h>
#include <math.h>

void UnitConverter(double value, char fromUnit, char toUnit)
{
    double conversionFactor = 0.0;
    switch (fromUnit)
    {
        case 'm':
            switch (toUnit)
            {
                case 'km':
                    conversionFactor = 1000.0;
                    break;
                case 'cm':
                    conversionFactor = 100.0;
                    break;
                case 'dm':
                    conversionFactor = 10.0;
                    break;
            }
            break;
        case 'kg':
            switch (toUnit)
            {
                case 'g':
                    conversionFactor = 1000.0;
                    break;
                case 't':
                    conversionFactor = 1000000.0;
                    break;
            }
            break;
        case 'L':
            switch (toUnit)
            {
                case 'ml':
                    conversionFactor = 1000.0;
                    break;
                case 'dl':
                    conversionFactor = 1000.0;
                    break;
            }
            break;
    }

    double convertedValue = value * conversionFactor;

    printf("%f %s converted to %f %s is %f", value, fromUnit, toUnit, convertedValue);
    printf("\n");
}

int main()
{
    UnitConverter(10.0, 'm', 'km');
    UnitConverter(50.0, 'kg', 'g');
    UnitConverter(20.0, 'L', 'ml');

    return 0;
}