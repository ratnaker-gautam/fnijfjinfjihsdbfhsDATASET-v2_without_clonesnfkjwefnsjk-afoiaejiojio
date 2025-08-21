//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: protected
#include <stdio.h>

typedef enum {
    CELSIUS,
    FAHRENHEIT,
    KELVIN
} TemperatureUnit;

typedef struct {
    double value;
    TemperatureUnit unit;
} Temperature;

Temperature convert_temperature(Temperature temperature, TemperatureUnit target_unit) {
    double converted_value;
    switch (temperature.unit) {
        case CELSIUS:
            if (target_unit == FAHRENHEIT) {
                converted_value = temperature.value * 9 / 5 + 32;
            } else if (target_unit == KELVIN) {
                converted_value = temperature.value + 273.15;
            } else {
                converted_value = temperature.value;
            }
            break;
        case FAHRENHEIT:
            if (target_unit == CELSIUS) {
                converted_value = (temperature.value - 32) * 5 / 9;
            } else if (target_unit == KELVIN) {
                converted_value = (temperature.value - 32) * 5 / 9 + 273.15;
            } else {
                converted_value = temperature.value;
            }
            break;
        case KELVIN:
            if (target_unit == CELSIUS) {
                converted_value = temperature.value - 273.15;
            } else if (target_unit == FAHRENHEIT) {
                converted_value = (temperature.value - 273.15) * 9 / 5 + 32;
            } else {
                converted_value = temperature.value;
            }
            break;
    }
    Temperature converted_temperature = {converted_value, target_unit};
    return converted_temperature;
}

int main() {
    Temperature temperature_celsius = {20, CELSIUS};
    Temperature temperature_fahrenheit = convert_temperature(temperature_celsius, FAHRENHEIT);
    Temperature temperature_kelvin = convert_temperature(temperature_celsius, KELVIN);

    printf("Celsius: %.1f\n", temperature_celsius.value);
    printf("Fahrenheit: %.1f\n", temperature_fahrenheit.value);
    printf("Kelvin: %.1f\n", temperature_kelvin.value);

    return 0;
}