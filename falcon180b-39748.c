//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONVERTERS 10

typedef struct {
    char name[20];
    double (*convert)(double);
} Converter;

Converter converters[MAX_CONVERTERS];
int num_converters;

void add_converter(char* name, double (*convert)(double)) {
    if (num_converters >= MAX_CONVERTERS) {
        printf("Error: Too many converters!\n");
        exit(1);
    }
    strcpy(converters[num_converters].name, name);
    converters[num_converters].convert = convert;
    num_converters++;
}

double convert_length(double value) {
    return value * 0.3048;
}

double convert_weight(double value) {
    return value * 0.453592;
}

double convert_volume(double value) {
    return value * 0.264172;
}

double convert_temperature(double value) {
    return (value - 32) * 5/9;
}

int main() {
    add_converter("Length", convert_length);
    add_converter("Weight", convert_weight);
    add_converter("Volume", convert_volume);
    add_converter("Temperature", convert_temperature);

    int choice;
    double value;

    do {
        printf("Choose a converter:\n");
        for (int i = 0; i < num_converters; i++) {
            printf("%d. %s\n", i+1, converters[i].name);
        }
        scanf("%d", &choice);

        printf("Enter a value to convert:\n");
        scanf("%lf", &value);

        Converter* converter = &converters[choice-1];
        double result = converter->convert(value);

        printf("Result: %.2lf %s = %.2lf %s\n", value, converter->name, result, converter->name);

    } while(choice!= 0);

    return 0;
}