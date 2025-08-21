//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureRecord;

int compareTemperatures(const void *a, const void *b) {
    TemperatureRecord *ra = (TemperatureRecord *)a;
    TemperatureRecord *rb = (TemperatureRecord *)b;

    return ra->temperature - rb->temperature;
}

int main() {
    FILE *fp;
    TemperatureRecord tempRecords[100];
    int numRecords = 0;
    double averageTemp;
    double maxTemp = -1000.0;
    double minTemp = 1000.0;
    time_t latestTimestamp = 0;
    char line[100];
    char *token;

    fp = fopen("temperature.log", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, ",");
        if (token != NULL) {
            tempRecords[numRecords].temperature = atof(token);
            token = strtok(NULL, ",");
            if (token != NULL) {
                tempRecords[numRecords].timestamp = atol(token);
            }
            numRecords++;
        }
    }

    fclose(fp);

    qsort(tempRecords, numRecords, sizeof(TemperatureRecord), compareTemperatures);

    averageTemp = 0.0;
    for (int i = 0; i < numRecords; i++) {
        if (tempRecords[i].timestamp > latestTimestamp) {
            latestTimestamp = tempRecords[i].timestamp;
        }
        averageTemp += tempRecords[i].temperature;
        if (tempRecords[i].temperature > maxTemp) {
            maxTemp = tempRecords[i].temperature;
        }
        if (tempRecords[i].temperature < minTemp) {
            minTemp = tempRecords[i].temperature;
        }
    }

    averageTemp /= numRecords;

    printf("Number of temperature records: %d\n", numRecords);
    printf("Average temperature: %.2f degC\n", averageTemp);
    printf("Maximum temperature: %.2f degC\n", maxTemp);
    printf("Minimum temperature: %.2f degC\n", minTemp);
    printf("Latest temperature: %.2f degC at %s\n", tempRecords[numRecords - 1].temperature, ctime(&tempRecords[numRecords - 1].timestamp));

    return EXIT_SUCCESS;
}