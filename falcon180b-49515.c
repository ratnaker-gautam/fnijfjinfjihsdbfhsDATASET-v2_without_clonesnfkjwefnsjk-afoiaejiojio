//Falcon-180B DATASET v1.0 Category: Data mining ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA 1000

typedef struct {
    int x;
    int y;
} DataPoint;

DataPoint generateData() {
    DataPoint data;
    data.x = rand() % 100;
    data.y = rand() % 100;
    return data;
}

void printData(DataPoint data) {
    printf("(%d, %d)\n", data.x, data.y);
}

int main() {
    srand(time(NULL));

    DataPoint data[MAX_DATA];
    int count = 0;

    while (count < MAX_DATA) {
        DataPoint newData = generateData();
        int found = 0;

        for (int i = 0; i < count; i++) {
            if (newData.x == data[i].x && newData.y == data[i].y) {
                found = 1;
                break;
            }
        }

        if (!found) {
            data[count] = newData;
            count++;
        }
    }

    printf("Data:\n");
    for (int i = 0; i < count; i++) {
        printData(data[i]);
    }

    return 0;
}