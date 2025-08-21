//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_DATA 1000
#define TEMP_DATA_INTERVAL 10 // seconds

typedef struct {
    time_t timestamp;
    double temperature;
} TempData;

int main() {
    int i, j;
    TempData tempData[MAX_TEMP_DATA];
    double avgTemp = 0.0;
    double maxTemp = 0.0;
    double minTemp = 0.0;
    time_t startTime, endTime;
    int tempDataCount = 0;

    srand(time(NULL));

    // initialize temperature data
    for (i = 0; i < MAX_TEMP_DATA; i++) {
        tempData[i].timestamp = 0;
        tempData[i].temperature = rand() % 100;
    }

    // start temperature monitoring
    startTime = time(NULL);
    while (tempDataCount < MAX_TEMP_DATA) {
        for (i = 0; i < MAX_TEMP_DATA; i++) {
            if (tempData[i].timestamp == 0) {
                tempData[i].timestamp = time(NULL);
                tempData[i].temperature = rand() % 100;
                tempDataCount++;
                break;
            }
        }
        sleep(TEMP_DATA_INTERVAL);
    }
    endTime = time(NULL);

    // calculate temperature statistics
    for (i = 0; i < MAX_TEMP_DATA; i++) {
        avgTemp += tempData[i].temperature;
        if (tempData[i].temperature > maxTemp) {
            maxTemp = tempData[i].temperature;
        }
        if (tempData[i].temperature < minTemp) {
            minTemp = tempData[i].temperature;
        }
    }
    avgTemp /= tempDataCount;

    // print temperature statistics
    printf("Temperature monitoring started at: %s\n", ctime(&startTime));
    printf("Temperature monitoring ended at: %s\n", ctime(&endTime));
    printf("Average temperature: %.2f degrees Celsius\n", avgTemp);
    printf("Maximum temperature: %.2f degrees Celsius\n", maxTemp);
    printf("Minimum temperature: %.2f degrees Celsius\n", minTemp);

    return 0;
}