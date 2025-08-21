//MISTRAL-7B DATASET v1.0 Category: Temperature Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

typedef struct {
    char name[10];
    float temperature;
} TemperatureUnit;

TemperatureUnit fahreneitUnit = {"Fahrenheit", 32.0};
TemperatureUnit celsiusUnit = {"Celsius", 0.0};

float fahreneitToCelsius(float fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

void printTemperature(TemperatureUnit temperatureUnit) {
    printf("%s temperature is: %.2f°%s\n", temperatureUnit.name, temperatureUnit.temperature, temperatureUnit.name[0] == 'C' ? "C" : "F");
}

void convertAndPrint(float fahrenheit) {
    float celsius = fahreneitToCelsius(fahrenheit);

    strcpy(celsiusUnit.name, "Celsius");
    celsiusUnit.temperature = celsius;

    printf("\nConverting %.2f°%s to °C:\n", fahrenheit, fahreneitUnit.name[0] == 'F' ? "F" : "C");
    printTemperature(fahreneitUnit);
    printTemperature(celsiusUnit);
}

int main(int argc, char **argv) {
    srand(time(NULL));
    float fahrenheit;

    if (argc > 1) {
        fahrenheit = atof(argv[1]);
    } else {
        fahrenheit = rand() % 200 + 32;
        printf("Randomly generated temperature in Fahrenheit: %.2f\n", fahrenheit);
    }

    printf("\nStart temperature conversion:\n");
    convertAndPrint(fahrenheit);

    return EXIT_SUCCESS;
}