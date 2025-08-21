//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMP_DATA 100
#define TEMP_DATA_INTERVAL_SECONDS 10

typedef struct {
    char name[20];
    double temp;
    time_t timestamp;
} TempData;

TempData tempData[MAX_TEMP_DATA];
int tempDataIndex = 0;

void addTempData(TempData* data) {
    tempData[tempDataIndex++] = *data;
    if (tempDataIndex >= MAX_TEMP_DATA) {
        tempDataIndex = 0;
    }
}

void printTempData() {
    int i = tempDataIndex - 1;
    while (i >= 0 && i < MAX_TEMP_DATA) {
        printf("%s: %.2f°C @ %s\n", tempData[i].name, tempData[i].temp, ctime(&tempData[i].timestamp));
        i--;
    }
}

int main() {
    srand(time(NULL));
    char tempSensorNames[10][20] = {"Sensor 1", "Sensor 2", "Sensor 3", "Sensor 4", "Sensor 5", "Sensor 6", "Sensor 7", "Sensor 8", "Sensor 9", "Sensor 10"};
    double tempSensorData[10] = {25.0, 27.5, 30.0, 22.5, 28.0, 26.5, 29.0, 24.5, 27.0, 25.5};
    for (int i = 0; i < 10; i++) {
        sprintf(tempData[tempDataIndex].name, "Temp Sensor %d", i + 1);
        tempData[tempDataIndex].temp = tempSensorData[i];
        tempData[tempDataIndex].timestamp = time(NULL);
        addTempData(&tempData[tempDataIndex]);
        tempSensorData[i] += rand() % 6 - 3;
    }

    while (1) {
        sleep(TEMP_DATA_INTERVAL_SECONDS);
        printTempData();
    }

    return 0;
}