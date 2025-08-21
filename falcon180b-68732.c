//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define MAX_TEMPERATURE_NAME_LENGTH 50

typedef struct {
    char name[MAX_TEMPERATURE_NAME_LENGTH];
    float temperature;
    time_t last_updated;
} Temperature;

Temperature temperatures[MAX_TEMPERATURES];
int num_temperatures = 0;

void add_temperature(char* name, float temp) {
    if (num_temperatures >= MAX_TEMPERATURES) {
        printf("Error: Maximum number of temperatures reached!\n");
        return;
    }

    Temperature temp_data;
    strncpy(temp_data.name, name, MAX_TEMPERATURE_NAME_LENGTH);
    temp_data.temperature = temp;
    temp_data.last_updated = time(NULL);

    temperatures[num_temperatures++] = temp_data;
}

void update_temperature(int index, float temp) {
    if (index >= num_temperatures) {
        printf("Error: Temperature not found!\n");
        return;
    }

    Temperature temp_data = temperatures[index];
    temp_data.temperature = temp;
    temp_data.last_updated = time(NULL);

    temperatures[index] = temp_data;
}

void print_temperatures() {
    printf("Current temperatures:\n");

    for (int i = 0; i < num_temperatures; i++) {
        Temperature temp_data = temperatures[i];
        printf("%s: %.2f°C\n", temp_data.name, temp_data.temperature);
    }
}

int main() {
    add_temperature("CPU", 60.0);
    add_temperature("GPU", 70.0);
    add_temperature("Motherboard", 45.0);

    for (int i = 0; i < num_temperatures; i++) {
        printf("Initial temperatures:\n");
        print_temperatures();
        sleep(5);
    }

    return 0;
}