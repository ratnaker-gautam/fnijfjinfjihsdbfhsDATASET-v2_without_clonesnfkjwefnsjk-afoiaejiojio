//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

enum TemperatureUnit {
    CELSIUS,
    FAHRENHEIT
};

double convert_temperature(double temperature, enum TemperatureUnit from_unit, enum TemperatureUnit to_unit) {
    if (from_unit == to_unit) {
        return temperature;
    }

    double result;
    switch (from_unit) {
        case CELSIUS:
            switch (to_unit) {
                case CELSIUS:
                    result = temperature;
                    break;
                case FAHRENHEIT:
                    result = (temperature * 9.0 / 5.0) + 32.0;
                    break;
            }
            break;
        case FAHRENHEIT:
            switch (to_unit) {
                case CELSIUS:
                    result = (temperature - 32.0) * 5.0 / 9.0;
                    break;
                case FAHRENHEIT:
                    result = temperature;
                    break;
            }
            break;
    }

    return result;
}

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char *input_ptr;
    char *end_ptr;
    enum TemperatureUnit from_unit, to_unit;
    double temperature;

    printf("Enter temperature value: ");
    if (fgets(input_buffer, MAX_LINE_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read input.\n");
        return 1;
    }

    input_ptr = input_buffer;
    from_unit = CELSIUS;
    to_unit = CELSIUS;

    if (strstr(input_buffer, "C")!= NULL) {
        from_unit = CELSIUS;
    } else if (strstr(input_buffer, "F")!= NULL) {
        from_unit = FAHRENHEIT;
    } else {
        fprintf(stderr, "Error: Invalid temperature unit.\n");
        return 1;
    }

    if (strstr(input_buffer, "C")!= NULL) {
        to_unit = CELSIUS;
    } else if (strstr(input_buffer, "F")!= NULL) {
        to_unit = FAHRENHEIT;
    } else {
        fprintf(stderr, "Error: Invalid temperature unit.\n");
        return 1;
    }

    temperature = strtod(input_ptr, &end_ptr);
    if (end_ptr == input_ptr) {
        fprintf(stderr, "Error: Invalid temperature value.\n");
        return 1;
    }

    double result = convert_temperature(temperature, from_unit, to_unit);
    printf("%.2f %c = %.2f %c\n", temperature, from_unit == CELSIUS? 'C' : 'F', result, to_unit == CELSIUS? 'C' : 'F');

    return 0;
}