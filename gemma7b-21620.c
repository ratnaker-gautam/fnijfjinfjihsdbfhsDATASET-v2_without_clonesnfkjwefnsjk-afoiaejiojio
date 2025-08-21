//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: calm
#include <stdio.h>
#include <math.h>

void UnitConverter(float value, char fromUnit, char toUnit)
{
    float conversionFactor = 0.0f;
    switch (fromUnit)
    {
        case 'm':
            switch (toUnit)
            {
                case 'km':
                    conversionFactor = 1000.0f;
                    break;
                case 'hg':
                    conversionFactor = 1000000.0f;
                    break;
                case 'g':
                    conversionFactor = 1000.0f;
                    break;
            }
            break;
        case 'kg':
            switch (toUnit)
            {
                case 'm':
                    conversionFactor = 0.001f;
                    break;
                case 'hg':
                    conversionFactor = 1000.0f;
                    break;
                case 'g':
                    conversionFactor = 1000.0f;
                    break;
            }
            break;
        case 'L':
            switch (toUnit)
            {
                case 'ml':
                    conversionFactor = 1000.0f;
                    break;
                case 'gal':
                    conversionFactor = 3.785f;
                    break;
            }
            break;
    }

    if (conversionFactor != 0.0f)
    {
        float convertedValue = value * conversionFactor;
        printf("%f %s converted to %f %s is %f\n", value, fromUnit, toUnit, convertedValue);
    }
    else
    {
        printf("Conversion not possible.\n");
    }
}

int main()
{
    UnitConverter(10.0f, 'm', 'kg');
    UnitConverter(20.0f, 'L', 'ml');

    return 0;
}