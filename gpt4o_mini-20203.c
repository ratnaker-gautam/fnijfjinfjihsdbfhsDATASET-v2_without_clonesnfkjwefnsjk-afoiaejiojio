//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SURVIVORS 100
#define MAX_SUPPLIES 50

typedef struct {
    int id;
    int water;
    int food;
    int medicine;
} Survivor;

typedef struct {
    int id;
    int water_needed;
    int food_needed;
    int medicine_needed;
    int supplies_available;
} SupplyPack;

int compareSupplies(const void* a, const void* b) {
    SupplyPack* supplyA = (SupplyPack*)a;
    SupplyPack* supplyB = (SupplyPack*)b;
    return supplyB->supplies_available - supplyA->supplies_available; // Descending order
}

void allocateSupplies(Survivor survivors[], int num_survivors, SupplyPack supplies[], int num_supplies) {
    for (int i = 0; i < num_survivors; i++) {
        printf("Allocating supplies for Survivor %d:\n", survivors[i].id);
        int total_water = survivors[i].water;
        int total_food = survivors[i].food;
        int total_medicine = survivors[i].medicine;

        for (int j = 0; j < num_supplies; j++) {
            if (supplies[j].supplies_available > 0) {
                if (total_water < supplies[j].water_needed) {
                    total_water += supplies[j].water_needed;
                    supplies[j].supplies_available--;
                    printf("  - Received water from Supply Pack %d\n", supplies[j].id);
                }
                if (total_food < supplies[j].food_needed) {
                    total_food += supplies[j].food_needed;
                    supplies[j].supplies_available--;
                    printf("  - Received food from Supply Pack %d\n", supplies[j].id);
                }
                if (total_medicine < supplies[j].medicine_needed) {
                    total_medicine += supplies[j].medicine_needed;
                    supplies[j].supplies_available--;
                    printf("  - Received medicine from Supply Pack %d\n", supplies[j].id);
                }
                if (total_water >= supplies[j].water_needed && total_food >= supplies[j].food_needed && total_medicine >= supplies[j].medicine_needed) {
                    break;  // Survivor has received enough supplies
                }
            }
        }
        printf("End of allocation for Survivor %d\n\n", survivors[i].id);
    }
}

int main() {
    Survivor survivors[MAX_SURVIVORS] = {
        {1, 5, 3, 2},
        {2, 7, 1, 3},
        {3, 2, 5, 4},
        {4, 4, 2, 1}
    };
    int num_survivors = 4;

    SupplyPack supplies[MAX_SUPPLIES] = {
        {1, 10, 5, 2, 5},
        {2, 3, 2, 2, 4},
        {3, 1, 1, 1, 3},
        {4, 6, 5, 5, 2},
        {5, 1, 0, 0, 10}
    };
    int num_supplies = 5;

    printf("Welcome to the Post-Apocalyptic Survivor Supply Allocation System!\n\n");
    printf("Sorting supply packs based on availability...\n");
    qsort(supplies, num_supplies, sizeof(SupplyPack), compareSupplies);

    allocateSupplies(survivors, num_survivors, supplies, num_supplies);

    printf("Supply allocation completed!\n");
    return 0;
}