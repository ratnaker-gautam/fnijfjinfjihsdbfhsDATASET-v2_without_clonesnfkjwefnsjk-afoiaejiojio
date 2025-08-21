//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_BINS 10
#define PROB_LOST_BAG 0.01

typedef struct {
    int id;
    int bin;
} Bag;

Bag bags[NUM_BAGS];
int bins[NUM_BINS];

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].bin = -1;
    }
    for (i = 0; i < NUM_BINS; i++) {
        bins[i] = -1;
    }
}

void print_bins() {
    int i;
    for (i = 0; i < NUM_BINS; i++) {
        if (bins[i] >= 0) {
            printf("Bin %d: ", i + 1);
            int j;
            for (j = 0; j < NUM_BAGS; j++) {
                if (bins[i] == j) {
                    printf("%d ", j);
                }
            }
            printf("\n");
        }
    }
}

int main() {
    init();
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int bin = rand() % NUM_BINS;
        while (bins[bin] >= 0) {
            bin = rand() % NUM_BINS;
        }
        bins[bin] = i;
        printf("Bag %d placed in bin %d\n", i + 1, bin + 1);
    }
    print_bins();
    return 0;
}