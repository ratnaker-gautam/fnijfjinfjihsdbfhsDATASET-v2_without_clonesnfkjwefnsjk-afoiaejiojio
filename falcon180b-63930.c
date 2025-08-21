//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_ROWS 10
#define MAX_COLS 10

struct Bag {
    int row;
    int col;
    int destRow;
    int destCol;
    int status;
};

void initBags(struct Bag bags[MAX_BAGS]) {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].row = rand() % MAX_ROWS;
        bags[i].col = rand() % MAX_COLS;
        bags[i].destRow = rand() % MAX_ROWS;
        bags[i].destCol = rand() % MAX_COLS;
        bags[i].status = 0;
    }
}

void printBags(struct Bag bags[MAX_BAGS]) {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: (%d,%d) -> (%d,%d)\n", i, bags[i].row, bags[i].col, bags[i].destRow, bags[i].destCol);
    }
}

void moveBag(struct Bag bags[MAX_BAGS], int bagId, int row, int col) {
    bags[bagId].row = row;
    bags[bagId].col = col;
}

int main() {
    struct Bag bags[MAX_BAGS];
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Initialize bags
    initBags(bags);

    // Print initial positions of bags
    printf("Initial positions of bags:\n");
    printBags(bags);

    // Simulate baggage handling for 1000 steps
    for (i = 0; i < 1000; i++) {
        // Move each bag one step closer to its destination
        int bagId = rand() % MAX_BAGS;
        int row = bags[bagId].row;
        int col = bags[bagId].col;
        int destRow = bags[bagId].destRow;
        int destCol = bags[bagId].destCol;

        if (row < destRow) {
            row++;
        } else if (row > destRow) {
            row--;
        }

        if (col < destCol) {
            col++;
        } else if (col > destCol) {
            col--;
        }

        moveBag(bags, bagId, row, col);
    }

    // Print final positions of bags
    printf("\nFinal positions of bags:\n");
    printBags(bags);

    return 0;
}