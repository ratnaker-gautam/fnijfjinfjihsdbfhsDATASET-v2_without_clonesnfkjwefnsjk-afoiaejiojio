//MISTRAL-7B DATASET v1.0 Category: Temperature Converter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Temperature {
    char name[10];
    float value;
} Temperature;

Temperature convertFahrenheitToCelsius(Temperature tempF) {
    Temperature tempC;
    tempC.value = (tempF.value - 32.0) * 5.0 / 9.0;
    strcpy(tempC.name, "Celsius");
    return tempC;
}

Temperature convertCelsiusToFahrenheit(Temperature tempC) {
    Temperature tempF;
    tempF.value = tempC.value * 9.0 / 5.0 + 32.0;
    strcpy(tempF.name, "Fahrenheit");
    return tempF;
}

Temperature convertCelsiusToKelvin(Temperature tempC) {
    Temperature tempK;
    tempK.value = tempC.value + 273.15;
    strcpy(tempK.name, "Kelvin");
    return tempK;
}

Temperature convertKelvinToCelsius(Temperature tempK) {
    Temperature tempC;
    tempC.value = tempK.value - 273.15;
    strcpy(tempC.name, "Celsius");
    return tempC;
}

Temperature convertFahrenheitToKelvin(Temperature tempF) {
    Temperature tempK;
    tempK.value = (tempF.value + 459.67) * 5.0 / 9.0;
    strcpy(tempK.name, "Kelvin");
    return tempK;
}

void printTemperature(Temperature temp) {
    printf("%.2f %s\n", temp.value, temp.name);
}

int main() {
    Temperature tempF = {32.0, "Fahrenheit"};
    Temperature tempC, tempK;

    printTemperature(tempF);
    tempC = convertFahrenheitToCelsius(tempF);
    printTemperature(tempC);
    tempK = convertCelsiusToKelvin(tempC);
    printTemperature(tempK);

    printf("\n");

    Temperature tempK2 = {300.0, "Kelvin"};
    tempC = convertKelvinToCelsius(tempK2);
    printTemperature(tempC);
    tempF = convertCelsiusToFahrenheit(tempC);
    printTemperature(tempF);

    return EXIT_SUCCESS;
}