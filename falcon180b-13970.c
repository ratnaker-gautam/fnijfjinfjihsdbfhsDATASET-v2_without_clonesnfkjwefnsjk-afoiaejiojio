//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMPERATURES 100
#define MAX_SAMPLES 1000

typedef struct {
    char name[20];
    int index;
    float temperature;
} Temperature;

Temperature temperatures[MAX_TEMPERATURES];
int num_temperatures = 0;

void add_temperature(char* name) {
    if (num_temperatures >= MAX_TEMPERATURES) {
        printf("Error: Maximum number of temperatures reached.\n");
        return;
    }

    int index = num_temperatures;
    strcpy(temperatures[index].name, name);
    temperatures[index].index = index;
    temperatures[index].temperature = 0;

    num_temperatures++;
}

void remove_temperature(int index) {
    if (index < 0 || index >= num_temperatures) {
        printf("Error: Invalid temperature index.\n");
        return;
    }

    for (int i = index; i < num_temperatures - 1; i++) {
        strcpy(temperatures[i].name, temperatures[i+1].name);
        temperatures[i].index = i;
        temperatures[i].temperature = temperatures[i+1].temperature;
    }

    num_temperatures--;
}

void set_temperature(int index, float value) {
    if (index < 0 || index >= num_temperatures) {
        printf("Error: Invalid temperature index.\n");
        return;
    }

    temperatures[index].temperature = value;
}

void get_temperature(int index, float* value) {
    if (index < 0 || index >= num_temperatures) {
        printf("Error: Invalid temperature index.\n");
        return;
    }

    *value = temperatures[index].temperature;
}

void print_temperatures() {
    printf("Temperatures:\n");
    for (int i = 0; i < num_temperatures; i++) {
        printf("%s: %.2f C\n", temperatures[i].name, temperatures[i].temperature);
    }
}

int main() {
    // Example usage
    add_temperature("CPU");
    add_temperature("GPU");
    set_temperature(0, 50);
    set_temperature(1, 60);
    print_temperatures();

    return 0;
}