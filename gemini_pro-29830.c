//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    CELSIUS,
    FAHRENHEIT,
    KELVIN
} temperature_unit;

typedef struct {
    float value;
    temperature_unit unit;
} temperature;

temperature convert_temperature(temperature temp, temperature_unit unit) {
    switch (temp.unit) {
        case CELSIUS:
            switch (unit) {
                case CELSIUS:
                    return temp;
                case FAHRENHEIT:
                    return (temperature) { .value = temp.value * 9 / 5 + 32, .unit = FAHRENHEIT };
                case KELVIN:
                    return (temperature) { .value = temp.value + 273.15, .unit = KELVIN };
            }
        case FAHRENHEIT:
            switch (unit) {
                case CELSIUS:
                    return (temperature) { .value = (temp.value - 32) * 5 / 9, .unit = CELSIUS };
                case FAHRENHEIT:
                    return temp;
                case KELVIN:
                    return (temperature) { .value = (temp.value - 32) * 5 / 9 + 273.15, .unit = KELVIN };
            }
        case KELVIN:
            switch (unit) {
                case CELSIUS:
                    return (temperature) { .value = temp.value - 273.15, .unit = CELSIUS };
                case FAHRENHEIT:
                    return (temperature) { .value = (temp.value - 273.15) * 9 / 5 + 32, .unit = FAHRENHEIT };
                case KELVIN:
                    return temp;
            }
    }

    return (temperature) { .value = 0, .unit = CELSIUS };
}

int main() {
    temperature temp = { .value = 20, .unit = CELSIUS };
    temperature converted_temp = convert_temperature(temp, FAHRENHEIT);

    printf("The converted temperature is: %.2f %s\n", converted_temp.value, converted_temp.unit == CELSIUS ? "Celsius" : converted_temp.unit == FAHRENHEIT ? "Fahrenheit" : "Kelvin");

    return EXIT_SUCCESS;
}