//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMPERATURES 100
#define MAX_TEMPERATURE_NAME_LENGTH 50

typedef struct {
    char name[MAX_TEMPERATURE_NAME_LENGTH];
    double temperature;
    time_t last_updated;
} Temperature;

Temperature temperatures[MAX_TEMPERATURES];
int temperature_count = 0;

void add_temperature(const char* name) {
    if (temperature_count >= MAX_TEMPERATURES) {
        printf("Error: Maximum number of temperatures reached.\n");
        return;
    }

    Temperature temp;
    strcpy(temp.name, name);
    temp.temperature = 0;
    temp.last_updated = time(NULL);

    temperatures[temperature_count++] = temp;
}

int get_temperature_index(const char* name) {
    for (int i = 0; i < temperature_count; i++) {
        if (strcmp(temperatures[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void update_temperature(const char* name, double new_temperature) {
    int index = get_temperature_index(name);

    if (index == -1) {
        printf("Error: Temperature not found.\n");
        return;
    }

    temperatures[index].temperature = new_temperature;
    temperatures[index].last_updated = time(NULL);
}

void print_temperatures() {
    printf("Name\tTemperature\tLast Updated\n");

    for (int i = 0; i < temperature_count; i++) {
        Temperature temp = temperatures[i];
        printf("%-50s\t%6.2f\t%s\n", temp.name, temp.temperature, ctime(&temp.last_updated));
    }
}

int main() {
    add_temperature("CPU");
    add_temperature("GPU");
    add_temperature("HDD");

    while (1) {
        print_temperatures();
        sleep(5);
    }

    return 0;
}