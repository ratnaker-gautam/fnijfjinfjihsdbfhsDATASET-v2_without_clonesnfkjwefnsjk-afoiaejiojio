//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define TEMPERATURE_FILE "temperatures.txt"

struct temperature {
    time_t timestamp;
    double value;
};

void add_temperature(double temp) {
    FILE* file = fopen(TEMPERATURE_FILE, "a");
    if (file == NULL) {
        printf("Unable to open %s\n", TEMPERATURE_FILE);
        exit(1);
    }

    struct temperature temp_data = {time(NULL), temp};
    fwrite(&temp_data, sizeof(struct temperature), 1, file);

    fclose(file);
}

void print_temperatures() {
    FILE* file = fopen(TEMPERATURE_FILE, "r");
    if (file == NULL) {
        printf("Unable to open %s\n", TEMPERATURE_FILE);
        exit(1);
    }

    struct temperature temp_data;
    int count = 0;

    while (fread(&temp_data, sizeof(struct temperature), 1, file) == 1) {
        if (count >= MAX_TEMPERATURES) {
            break;
        }

        printf("%s: %.2f\n", ctime(&temp_data.timestamp), temp_data.value);
        count++;
    }

    fclose(file);
}

int main() {
    add_temperature(20.5);
    add_temperature(21.3);
    add_temperature(22.1);

    print_temperatures();

    return 0;
}