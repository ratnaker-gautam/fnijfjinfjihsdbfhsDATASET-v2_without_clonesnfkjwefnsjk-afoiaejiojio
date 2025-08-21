//MISTRAL-7B DATASET v1.0 Category: Unit converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MINIMUM_TEMP  -320.0 // Kelvin
#define MAXIMUM_TEMP  300.0 // Kelvin

typedef struct {
    char symbol;
    char *name;
    double conversion_factor;
} Unit;

Unit units[] = {
    {'F', "Fahrenheit", 32.0},
    {'C', "Celsius", 1.0},
    {'K', "Kelvin", 1.0},
};

void print_units() {
    int i;
    for (i = 0; i < 3; i++) {
        printf("%c) %s\n", units[i].symbol, units[i].name);
    }
}

void convert(Unit from, Unit to, double temperature) {
    switch (from.symbol) {
        case 'F':
            switch (to.symbol) {
                case 'C':
                    temperature = (temperature - 32.0) * 5.0 / 9.0;
                    break;
                case 'K':
                    temperature = (temperature + 459.67) * 5.0 / 9.0;
                    break;
            }
            break;
        case 'C':
            switch (to.symbol) {
                case 'F':
                    temperature = temperature * 9.0 / 5.0 + 32.0;
                    break;
                case 'K':
                    temperature += 273.15;
                    break;
            }
            break;
        case 'K':
            switch (to.symbol) {
                case 'F':
                    temperature = temperature - 273.15;
                    temperature *= 9.0 / 5.0;
                    temperature += 32.0;
                    break;
                case 'C':
                    temperature -= 273.15;
                    break;
            }
            break;
    }

    printf("%.2f %c = %.2f %c\n", temperature, from.symbol, temperature * units[to.symbol - '0'].conversion_factor, to.symbol);
}

void converter_menu() {
    Unit from, to;
    double temperature;

    while (1) {
        print_units();
        printf("\nEnter temperature unit (F/C/K): ");
        scanf("%c", &from.symbol);

        if (from.symbol < 'F' || from.symbol > 'K') {
            printf("Invalid temperature unit.\n");
            continue;
        }

        printf("Enter temperature unit to convert to (F/C/K): ");
        scanf("%c", &to.symbol);

        if (to.symbol < 'F' || to.symbol > 'K') {
            printf("Invalid temperature unit.\n");
            continue;
        }

        printf("Enter temperature: ");
        scanf("%lf", &temperature);

        if (temperature < MINIMUM_TEMP || temperature > MAXIMUM_TEMP) {
            printf("Temperature is out of range.\n");
            continue;
        }

        convert(from, to, temperature);
        break;
    }
}

int main() {
    converter_menu();
    return 0;
}