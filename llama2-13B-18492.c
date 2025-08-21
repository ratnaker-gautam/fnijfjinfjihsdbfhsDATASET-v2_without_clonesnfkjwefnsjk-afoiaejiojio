//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define UNIT_CONVERTER_VERSION "1.0.0 RC1"

#define MAX_UNITS 10
#define MAX_CONVERSIONS 5

typedef struct unit_t {
    char *name;
    double factor;
} unit_t;

static unit_t units[MAX_UNITS] = {
    {"inch", 2.54},
    {"foot", 12.0},
    {"yard", 36.0},
    {"mile", 5280.0},
    {"cm", 10.0},
    {"m", 1000.0},
    {"km", 1000000.0}
};

static int num_units = sizeof(units) / sizeof(units[0]);

void print_units(void) {
    printf("Available units:\n");
    for (int i = 0; i < num_units; i++) {
        printf("  %s (%.2f %s)\n", units[i].name, units[i].factor, units[i].name);
    }
}

int main(void) {
    srand(time(NULL));

    char input[10];
    char unit_name[10];
    double value;
    int conversion_count = 0;

    print_units();

    while (1) {
        printf("Enter a value: ");
        fgets(input, 10, stdin);
        if (sscanf(input, "%lf %9s", &value, unit_name) == 2) {
            for (int i = 0; i < num_units; i++) {
                if (strcmp(unit_name, units[i].name) == 0) {
                    conversion_count++;
                    value *= units[i].factor;
                    break;
                }
            }
            printf("Value in %s: %f\n", unit_name, value);
        }
        else {
            printf("Invalid input. Try again.\n");
        }

        if (conversion_count >= MAX_CONVERSIONS) {
            printf("You have reached the maximum number of conversions allowed. Exiting...\n");
            break;
        }
    }

    return 0;
}