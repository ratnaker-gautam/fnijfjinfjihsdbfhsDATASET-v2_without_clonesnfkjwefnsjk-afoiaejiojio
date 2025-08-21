//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMPERATURES 100
#define MIN_TEMPERATURE -273.15
#define MAX_TEMPERATURE 1000.0

typedef struct {
    char name[50];
    double temperature;
    time_t timestamp;
} Temperature;

void addTemperature(Temperature *temperatures, int *numTemperatures, char *name, double temperature) {
    if (*numTemperatures >= MAX_TEMPERATURES) {
        printf("Error: Maximum number of temperatures reached.\n");
        return;
    }

    strcpy(temperatures[*numTemperatures].name, name);
    temperatures[*numTemperatures].temperature = temperature;
    temperatures[*numTemperatures].timestamp = time(NULL);

    (*numTemperatures)++;
}

void removeTemperature(Temperature *temperatures, int *numTemperatures, char *name) {
    int i;

    for (i = 0; i < *numTemperatures; i++) {
        if (strcmp(temperatures[i].name, name) == 0) {
            memmove(&temperatures[i], &temperatures[i + 1], (*numTemperatures - i - 1) * sizeof(Temperature));
            (*numTemperatures)--;
            break;
        }
    }
}

void printTemperatures(Temperature *temperatures, int numTemperatures) {
    int i;

    printf("Name\tTemperature\tTimestamp\n");
    for (i = 0; i < numTemperatures; i++) {
        printf("%s\t%.2f\t%s", temperatures[i].name, temperatures[i].temperature, ctime(&temperatures[i].timestamp));
    }
}

int main() {
    Temperature temperatures[MAX_TEMPERATURES];
    int numTemperatures = 0;

    while (1) {
        printf("Enter name of temperature sensor (or 'list' to view temperatures):\n");
        scanf("%s", temperatures[numTemperatures].name);

        if (strcmp(temperatures[numTemperatures].name, "list") == 0) {
            printTemperatures(temperatures, numTemperatures);
        } else {
            printf("Enter temperature (in Celsius):\n");
            scanf("%lf", &temperatures[numTemperatures].temperature);

            if (temperatures[numTemperatures].temperature < MIN_TEMPERATURE || temperatures[numTemperatures].temperature > MAX_TEMPERATURE) {
                printf("Error: Temperature out of range.\n");
            } else {
                addTemperature(temperatures, &numTemperatures, temperatures[numTemperatures].name, temperatures[numTemperatures].temperature);
            }
        }
    }

    return 0;
}