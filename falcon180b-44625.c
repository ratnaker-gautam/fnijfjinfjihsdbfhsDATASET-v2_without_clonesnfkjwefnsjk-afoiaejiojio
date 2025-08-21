//Falcon-180B DATASET v1.0 Category: Data mining ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_ATTRIBUTES 100

typedef struct {
    char *name;
    int value;
} item;

typedef struct {
    char *name;
    double value;
} attribute;

void generateData(item *items, int numItems, attribute *attributes, int numAttributes) {
    srand(time(NULL));
    for (int i = 0; i < numItems; i++) {
        for (int j = 0; j < numAttributes; j++) {
            attributes[j].value = rand() % 100;
        }
        items[i].value = rand() % 100;
        items[i].name = malloc(10 * sizeof(char));
        sprintf(items[i].name, "Item %d", i + 1);
    }
}

void printItems(item *items, int numItems, attribute *attributes, int numAttributes) {
    for (int i = 0; i < numItems; i++) {
        printf("Item %s: ", items[i].name);
        for (int j = 0; j < numAttributes; j++) {
            printf("%s: %d ", attributes[j].name, items[i].value * attributes[j].value);
        }
        printf("\n");
    }
}

int main() {
    item items[MAX_ITEMS];
    attribute attributes[MAX_ATTRIBUTES];
    int numItems = 50;
    int numAttributes = 5;

    generateData(items, numItems, attributes, numAttributes);
    printItems(items, numItems, attributes, numAttributes);

    return 0;
}