//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNITS 7
#define UNIT_NAMES "m, kg, s, K, A, mol, cd"
#define UNIT_CONVERSIONS "1, 1, 1, 1, 1, 1, 1"

#define MAX_UNITS 10

typedef struct {
    char name[4];
    float conversion;
} Unit;

Unit units[MAX_UNITS];

void init_units() {
    int i;
    for(i = 0; i < UNITS; i++) {
        strncpy(units[i].name, UNIT_NAMES + i*3, 3);
        units[i].conversion = atof(UNIT_CONVERSIONS + i*3);
    }
}

int get_unit_index(char* name) {
    int i;
    for(i = 0; i < UNITS; i++) {
        if(strcmp(name, units[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

float convert(float value, int from_unit, int to_unit) {
    return value * units[to_unit].conversion / units[from_unit].conversion;
}

int main() {
    init_units();

    char input[100];
    while(fgets(input, sizeof(input), stdin)!= NULL) {
        int from_unit = -1, to_unit = -1;
        char* value_str = strtok(input, " ");
        while(value_str!= NULL) {
            int unit_index = get_unit_index(value_str);
            if(unit_index >= 0) {
                if(from_unit == -1) {
                    from_unit = unit_index;
                } else if(to_unit == -1) {
                    to_unit = unit_index;
                } else {
                    printf("Error: Too many units specified.\n");
                    return 1;
                }
            }
            value_str = strtok(NULL, " ");
        }
        if(from_unit == -1 || to_unit == -1) {
            printf("Error: Units not specified.\n");
            continue;
        }
        float value = atof(input);
        float result = convert(value, from_unit, to_unit);
        printf("%.2f %s = %.2f %s\n", value, units[from_unit].name, result, units[to_unit].name);
    }

    return 0;
}