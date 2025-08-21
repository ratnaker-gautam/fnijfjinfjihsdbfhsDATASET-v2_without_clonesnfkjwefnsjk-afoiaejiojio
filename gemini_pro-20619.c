//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

enum TemperatureScale {CELSIUS, FAHRENHEIT, KELVIN};

struct Temperature {
    float value;
    enum TemperatureScale scale;
};

struct Temperature convertTemperature(struct Temperature temperature, enum TemperatureScale targetScale) {
    struct Temperature convertedTemperature;
    convertedTemperature.scale = targetScale;

    switch (temperature.scale) {
        case CELSIUS:
            switch (targetScale) {
                case CELSIUS:
                    convertedTemperature.value = temperature.value;
                    break;
                case FAHRENHEIT:
                    convertedTemperature.value = (temperature.value * 9 / 5) + 32;
                    break;
                case KELVIN:
                    convertedTemperature.value = temperature.value + 273.15;
                    break;
            }
            break;
        case FAHRENHEIT:
            switch (targetScale) {
                case CELSIUS:
                    convertedTemperature.value = (temperature.value - 32) * 5 / 9;
                    break;
                case FAHRENHEIT:
                    convertedTemperature.value = temperature.value;
                    break;
                case KELVIN:
                    convertedTemperature.value = (temperature.value - 32) * 5 / 9 + 273.15;
                    break;
            }
            break;
        case KELVIN:
            switch (targetScale) {
                case CELSIUS:
                    convertedTemperature.value = temperature.value - 273.15;
                    break;
                case FAHRENHEIT:
                    convertedTemperature.value = (temperature.value - 273.15) * 9 / 5 + 32;
                    break;
                case KELVIN:
                    convertedTemperature.value = temperature.value;
                    break;
            }
            break;
    }

    return convertedTemperature;
}

void printTemperature(struct Temperature temperature) {
    switch (temperature.scale) {
        case CELSIUS:
            printf("%.2f degrees Celsius\n", temperature.value);
            break;
        case FAHRENHEIT:
            printf("%.2f degrees Fahrenheit\n", temperature.value);
            break;
        case KELVIN:
            printf("%.2f degrees Kelvin\n", temperature.value);
            break;
    }
}

int main() {
    struct Temperature temperature = {20.0, CELSIUS};

    printf("Original temperature: ");
    printTemperature(temperature);

    struct Temperature convertedTemperature = convertTemperature(temperature, FAHRENHEIT);

    printf("Converted temperature: ");
    printTemperature(convertedTemperature);

    return 0;
}