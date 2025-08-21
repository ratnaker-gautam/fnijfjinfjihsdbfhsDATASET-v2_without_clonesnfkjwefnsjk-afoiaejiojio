//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 1000
#define MAX_CATEGORIES 10

typedef struct {
    char name[100];
    int count;
} Category;

typedef struct {
    int dataPoint;
    int category;
} DataPoint;

void generateRandomData(DataPoint* data, int numDataPoints, int numCategories) {
    srand(time(NULL));
    for (int i = 0; i < numDataPoints; i++) {
        data[i].dataPoint = rand() % 100;
        data[i].category = rand() % numCategories;
    }
}

void printData(DataPoint* data, int numDataPoints) {
    for (int i = 0; i < numDataPoints; i++) {
        printf("%d %d\n", data[i].dataPoint, data[i].category);
    }
}

void countCategories(DataPoint* data, int numDataPoints, Category* categories) {
    for (int i = 0; i < numDataPoints; i++) {
        for (int j = 0; j < MAX_CATEGORIES; j++) {
            if (categories[j].count == 0) {
                categories[j].count = 1;
                categories[j].name[0] = '\0';
            }
        }
        int category = data[i].category;
        if (category >= 0 && category < MAX_CATEGORIES) {
            categories[category].count++;
        }
    }
}

void printCategories(Category* categories, int numCategories) {
    for (int i = 0; i < numCategories; i++) {
        if (categories[i].count > 0) {
            printf("%s: %d\n", categories[i].name, categories[i].count);
        }
    }
}

int main() {
    DataPoint data[MAX_DATA_POINTS];
    Category categories[MAX_CATEGORIES];
    int numDataPoints = rand() % MAX_DATA_POINTS + 1;
    int numCategories = rand() % MAX_CATEGORIES + 1;

    generateRandomData(data, numDataPoints, numCategories);
    countCategories(data, numDataPoints, categories);
    printData(data, numDataPoints);
    printCategories(categories, numCategories);

    return 0;
}