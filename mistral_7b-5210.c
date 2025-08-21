//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double value;
    char unit;
} Units;

void convert(Units source, Units destination) {
    double conversionFactor;

    switch (source.unit) {
        case 'm':
            switch (destination.unit) {
                case 'cm':
                    conversionFactor = 100.0;
                    break;
                case 'km':
                    conversionFactor = 0.001;
                    break;
                default:
                    printf("Invalid destination unit.\n");
                    return;
            }
            break;
        case 'l':
            switch (destination.unit) {
                case 'ml':
                    conversionFactor = 1000.0;
                    break;
                case 'gal':
                    conversionFactor = 0.264172;
                    break;
                default:
                    printf("Invalid destination unit.\n");
                    return;
            }
            break;
        case 'kg':
            switch (destination.unit) {
                case 'g':
                    conversionFactor = 1000.0;
                    break;
                case 'lb':
                    conversionFactor = 2.20462;
                    break;
                default:
                    printf("Invalid destination unit.\n");
                    return;
            }
            break;
        default:
            printf("Invalid source unit.\n");
            return;
    }

    printf("Convert %0.2lf %c to %c: %0.2lf\n", source.value, source.unit, destination.unit, source.value * conversionFactor);
}

int main() {
    Units source = {3.5, 'm'};
    Units destination = {0, 'l'};

    printf("Before conversion:\n");
    printf("Value: %0.2lf %c\n", source.value, source.unit);

    convert(source, destination);

    return 0;
}