//MISTRAL-7B DATASET v1.0 Category: Temperature Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Temperature {
    char unit;
    float value;
} Temperature;

void fahrenheit_to_celsius(Temperature* temp) {
    temp->value = (temp->value - 32.0) * 5.0 / 9.0;
}

void celsius_to_fahrenheit(Temperature* temp) {
    temp->value = temp->value * 9.0 / 5.0 + 32.0;
}

void print_temperature(const Temperature* temp) {
    printf("%.2f%c\n", temp->value, temp->unit);
}

int main() {
    Temperature f_temp = {'F', 72.0};
    Temperature c_temp = {'C', 22.0};

    printf("Original temperatures:\n");
    print_temperature(&f_temp);
    print_temperature(&c_temp);

    printf("\nConverting Fahrenheit to Celsius:\n");
    fahrenheit_to_celsius(&f_temp);
    print_temperature(&f_temp); // This line is for demonstrating that the original Fahrenheit temperature is preserved
    print_temps_between(&f_temp, &c_temp, 'F', 'C');
    print_temperature(&f_temp);

    printf("\nConverting Celsius to Fahrenheit:\n");
    celsius_to_fahrenheit(&c_temp);
    print_temperature(&c_temp); // This line is for demonstrating that the original Celsius temperature is preserved
    print_temps_between(&c_temp, &f_temp, 'C', 'F');
    print_temperature(&c_temp);

    return EXIT_SUCCESS;
}

void print_temps_between(const Temperature* from, const Temperature* to, char from_unit, char to_unit) {
    Temperature temp = {' ', 0.0};
    float step = from->unit == 'F' ? 1.0 : 0.5;

    printf("Converting %c%c to %c%c and back:\n", from_unit, from->value, to_unit, to->value);

    do {
        if (from->unit == 'F') {
            fahrenheit_to_celsius(&temp);
        } else {
            celsius_to_fahrenheit(&temp);
        }

        print_temperature(&temp);
        temp.value += step;
    } while (temp.value < from->value + 10.0 && temp.value < to->value);
}