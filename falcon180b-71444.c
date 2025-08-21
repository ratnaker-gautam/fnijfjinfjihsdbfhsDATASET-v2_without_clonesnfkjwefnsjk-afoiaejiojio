//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_DATA 1000

typedef struct {
    float temp;
    time_t timestamp;
} TempData;

void init_temp_data(TempData* temp_data, int size) {
    for (int i = 0; i < size; i++) {
        temp_data[i].temp = 0;
        temp_data[i].timestamp = 0;
    }
}

void add_temp_data(TempData* temp_data, float temp, time_t timestamp) {
    for (int i = 0; i < MAX_TEMP_DATA; i++) {
        if (temp_data[i].temp == 0) {
            temp_data[i].temp = temp;
            temp_data[i].timestamp = timestamp;
            break;
        }
    }
}

void print_temp_data(TempData* temp_data, int size) {
    for (int i = 0; i < size; i++) {
        if (temp_data[i].temp!= 0) {
            printf("Temp: %.2f, Timestamp: %ld\n", temp_data[i].temp, temp_data[i].timestamp);
        }
    }
}

int main() {
    TempData temp_data[MAX_TEMP_DATA];
    init_temp_data(temp_data, MAX_TEMP_DATA);

    while (TRUE) {
        float temp = rand() % 100;
        time_t timestamp = time(NULL);
        add_temp_data(temp_data, temp, timestamp);

        printf("Current Temperature: %.2f\n", temp);

        sleep(1);
    }

    return 0;
}