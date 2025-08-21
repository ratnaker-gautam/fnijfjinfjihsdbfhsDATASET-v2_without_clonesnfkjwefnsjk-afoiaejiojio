//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define DEBUG 0

#define MAX_LIGHTS 10
#define MIN_LIGHT_VALUE 0
#define MAX_LIGHT_VALUE 100

typedef struct {
    char name[50];
    int value;
    int min_value;
    int max_value;
} light_t;

light_t lights[MAX_LIGHTS];

int light_count = 0;

void add_light(char* name, int value, int min_value, int max_value) {
    if (light_count >= MAX_LIGHTS) {
        printf("Maximum number of lights reached.\n");
        return;
    }

    strcpy(lights[light_count].name, name);
    lights[light_count].value = value;
    lights[light_count].min_value = min_value;
    lights[light_count].max_value = max_value;

    light_count++;
}

void set_light_value(int light_index, int value) {
    if (light_index < 0 || light_index >= light_count) {
        printf("Invalid light index.\n");
        return;
    }

    if (value < lights[light_index].min_value || value > lights[light_index].max_value) {
        printf("Value out of range.\n");
        return;
    }

    lights[light_index].value = value;
}

void print_light_values() {
    for (int i = 0; i < light_count; i++) {
        printf("%s: %d\n", lights[i].name, lights[i].value);
    }
}

int main() {
    add_light("Living room", 50, 0, 100);
    add_light("Bedroom", 75, 0, 100);
    add_light("Kitchen", 100, 0, 100);

    set_light_value(0, 25);
    set_light_value(1, 50);
    set_light_value(2, 75);

    print_light_values();

    return 0;
}