//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int weight;
    int value; // value can represent the delivery fee
} Package;

int comparePackages(const void *a, const void *b) {
    Package *pkgA = (Package *)a;
    Package *pkgB = (Package *)b;
    
    // We prioritize packages by their value-to-weight ratio
    double ratioA = (double)pkgA->value / pkgA->weight;
    double ratioB = (double)pkgB->value / pkgB->weight;

    if (ratioA < ratioB) {
        return 1;
    } else if (ratioA > ratioB) {
        return -1;
    } else {
        return 0;
    }
}

void deliverPackages(Package *packages, int numPackages, int truckCapacity) {
    qsort(packages, numPackages, sizeof(Package), comparePackages);

    int totalWeight = 0;
    int totalValue = 0;
    int i;
    
    printf("Delivering packages:\n");
    for (i = 0; i < numPackages; i++) {
        if (totalWeight + packages[i].weight <= truckCapacity) {
            totalWeight += packages[i].weight;
            totalValue += packages[i].value;
            printf("Delivering Package ID: %d, Weight: %d, Value: %d\n",
                   packages[i].id, packages[i].weight, packages[i].value);
        } else {
            printf("Cannot deliver Package ID: %d, Weight: %d, Value: %d - Truck capacity exceeded!\n",
                   packages[i].id, packages[i].weight, packages[i].value);
        }
    }

    printf("Total weight delivered: %d\n", totalWeight);
    printf("Total delivery value: %d\n", totalValue);
}

int main() {
    int numPackages = 5;
    Package packages[] = {
        {1, 2, 10},
        {2, 3, 15},
        {3, 8, 40},
        {4, 1, 5},
        {5, 5, 25}
    };

    int truckCapacity = 10;

    deliverPackages(packages, numPackages, truckCapacity);

    return 0;
}