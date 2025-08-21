//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define UNIT_CONVERTER_MAX_LENGTH 1024
#define UNIT_CONVERTER_DEFAULT_UNIT "cm"

typedef struct {
    char unit[UNIT_CONVERTER_MAX_LENGTH];
    double value;
} unit_converter_t;

unit_converter_t unit_converter[10];

void init_unit_converter(void) {
    int i;

    for (i = 0; i < 10; i++) {
        unit_converter[i].unit[0] = '\0';
        unit_converter[i].value = 0.0;
    }
}

void add_unit(const char* unit_name, double value) {
    int i;

    for (i = 0; i < 10; i++) {
        if (strcmp(unit_converter[i].unit, unit_name) == 0) {
            unit_converter[i].value = value;
            break;
        }
    }

    if (i == 10) {
        printf("Error: Maximum number of units reached. Please remove some units before adding new ones.\n");
    }
}

void convert_unit(const char* from_unit, const char* to_unit, double value) {
    int from_index, to_index;

    for (from_index = 0; from_index < 10; from_index++) {
        if (strcmp(unit_converter[from_index].unit, from_unit) == 0) {
            break;
        }
    }

    for (to_index = 0; to_index < 10; to_index++) {
        if (strcmp(unit_converter[to_index].unit, to_unit) == 0) {
            break;
        }
    }

    if (from_index == 10 || to_index == 10) {
        printf("Error: Invalid unit specified. Please enter a valid unit.\n");
        return;
    }

    unit_converter[from_index].value = value;
    unit_converter[to_index].value = value;

    printf("Unit converted: %s -> %s\n", from_unit, to_unit);
}

int main(void) {
    srand(time(NULL));

    init_unit_converter();

    for (int i = 0; i < 10; i++) {
        char unit_name[UNIT_CONVERTER_MAX_LENGTH];
        double value;

        printf("Enter unit: ");
        fgets(unit_name, UNIT_CONVERTER_MAX_LENGTH, stdin);
        value = rand() / (double)RAND_MAX;

        add_unit(unit_name, value);
    }

    printf("Units available: ");
    for (int i = 0; i < 10; i++) {
        printf("%s, ", unit_converter[i].unit);
    }
    printf("\n");

    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            convert_unit(unit_converter[i].unit, unit_converter[j].unit, unit_converter[i].value);
        }
    }

    return 0;
}