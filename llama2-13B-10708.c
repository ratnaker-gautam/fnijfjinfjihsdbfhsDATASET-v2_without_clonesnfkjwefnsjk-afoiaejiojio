//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: minimalist
#include <stdio.h>
#include <string.h>

#define MAX_UNITS 5
#define MAX_INPUT_LENGTH 20

typedef struct {
    char name[20];
    double value;
} unit_t;

unit_t units[MAX_UNITS] = {
    {"cm", 10},
    {"m", 100},
    {"km", 100000},
    {"g", 100},
    {"kg", 100000}
};

int main() {
    char input[MAX_INPUT_LENGTH];
    char unit_name[20];
    double value;

    printf("Welcome to the unit converter!\n");

    while (1) {
        printf("Enter a value: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);

        // Parse the input and convert to the desired unit
        for (int i = 0; i < MAX_UNITS; i++) {
            if (strcmp(units[i].name, input) == 0) {
                value = units[i].value;
                break;
            }
        }

        if (value == 0) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        printf("Value in %s: %f\n", unit_name, value);

        // Ask the user for the next input
        printf("Enter another value (or 'q' to quit): ");
    }

    return 0;
}