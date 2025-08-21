//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMP_HISTORY 100
#define MAX_TEMP_HISTORY_TIME 60 * 5 // 5 minutes

typedef struct {
    float temp;
    time_t time;
} TempHistory;

TempHistory tempHistory[MAX_TEMP_HISTORY];
int tempHistoryIndex = 0;
int tempHistorySize = 0;

void addTempHistory(float temp) {
    if (tempHistorySize >= MAX_TEMP_HISTORY) {
        tempHistorySize = 0;
        tempHistoryIndex = 0;
    }
    tempHistory[tempHistoryIndex].temp = temp;
    tempHistory[tempHistoryIndex].time = time(NULL);
    tempHistoryIndex++;
    tempHistorySize++;
}

void printTempHistory() {
    for (int i = 0; i < tempHistorySize; i++) {
        TempHistory history = tempHistory[(tempHistoryIndex - i + MAX_TEMP_HISTORY) % MAX_TEMP_HISTORY];
        printf("%.2f°C at %s\n", history.temp, ctime(&history.time));
    }
}

int main() {
    srand(time(NULL));

    float temp = rand() % 101;
    addTempHistory(temp);

    while (1) {
        sleep(1);
        float newTemp = rand() % 101;
        addTempHistory(newTemp);
        if (tempHistorySize >= MAX_TEMP_HISTORY) {
            tempHistorySize = 0;
            tempHistoryIndex = 0;
        }
        if (difftime(time(NULL), tempHistory[tempHistoryIndex - 1].time) > MAX_TEMP_HISTORY_TIME) {
            tempHistoryIndex = (tempHistoryIndex + 1) % MAX_TEMP_HISTORY;
        }
        tempHistory[tempHistoryIndex].temp = newTemp;
        tempHistory[tempHistoryIndex].time = time(NULL);
        tempHistoryIndex++;
        tempHistorySize++;

        if (tempHistorySize >= MAX_TEMP_HISTORY) {
            printTempHistory();
        }
    }

    return 0;
}