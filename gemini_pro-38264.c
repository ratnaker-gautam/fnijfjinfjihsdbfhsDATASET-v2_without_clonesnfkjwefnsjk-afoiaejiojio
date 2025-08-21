//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

enum TemperatureUnit {
    CELSIUS,
    FAHRENHEIT
};

struct Temperature {
    double value;
    enum TemperatureUnit unit;
};

struct Temperature convert_temperature(struct Temperature temperature, enum TemperatureUnit target_unit) {
    struct Temperature converted_temperature = {
        .value = 0.0,
        .unit = target_unit
    };

    if (temperature.unit == CELSIUS) {
        if (target_unit == FAHRENHEIT) {
            converted_temperature.value = (temperature.value * 9 / 5) + 32;
        }
    } else if (temperature.unit == FAHRENHEIT) {
        if (target_unit == CELSIUS) {
            converted_temperature.value = (temperature.value - 32) * 5 / 9;
        }
    }

    return converted_temperature;
}

void print_temperature(struct Temperature temperature) {
    char *unit_string;

    switch (temperature.unit) {
        case CELSIUS:
            unit_string = "°C";
            break;
        case FAHRENHEIT:
            unit_string = "°F";
            break;
    }

    printf("%f%s", temperature.value, unit_string);
}

int main() {
    struct Temperature temperature = {
        .value = 20.0,
        .unit = CELSIUS
    };

    printf("Original temperature: ");
    print_temperature(temperature);
    printf("\n");

    temperature = convert_temperature(temperature, FAHRENHEIT);

    printf("Converted temperature: ");
    print_temperature(temperature);
    printf("\n");

    return 0;
}