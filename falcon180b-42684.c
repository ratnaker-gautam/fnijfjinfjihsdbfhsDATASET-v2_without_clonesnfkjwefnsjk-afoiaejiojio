//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char *input_pointer = input_buffer;
    char *token;
    int celsius, fahrenheit;

    printf("Welcome to the Shocked Temperature Converter!\n");
    printf("Please enter a temperature in Celsius, followed by a space, and then a temperature in Fahrenheit:\n");
    fgets(input_buffer, MAX_LINE_LENGTH, stdin);

    token = strtok(input_buffer, " ");
    if (token == NULL) {
        printf("Error: Invalid input.\n");
        return 1;
    }

    celsius = atoi(token);

    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Error: Invalid input.\n");
        return 1;
    }

    fahrenheit = atoi(token);

    if (celsius < -273.15 || celsius > 1000 || fahrenheit < -459.67 || fahrenheit > 1000) {
        printf("Error: Invalid temperature range.\n");
        return 1;
    }

    printf("You entered %d degrees Celsius and %d degrees Fahrenheit.\n", celsius, fahrenheit);

    if (celsius == fahrenheit) {
        printf("The temperature is the same in both Celsius and Fahrenheit.\n");
    } else if (celsius < 0) {
        printf("The temperature in Celsius is below freezing.\n");
    } else if (celsius > 0) {
        printf("The temperature in Celsius is above freezing.\n");
    } else if (fahrenheit < 32) {
        printf("The temperature in Fahrenheit is below freezing.\n");
    } else if (fahrenheit > 32) {
        printf("The temperature in Fahrenheit is above freezing.\n");
    } else {
        printf("The temperature is the same in both Celsius and Fahrenheit.\n");
    }

    return 0;
}