//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int clueID;
    int importance;
} Clue;

int compare(const void *a, const void *b) {
    return ((Clue*)b)->importance - ((Clue*)a)->importance; // Sort in descending order of importance
}

void solveMystery(Clue clues[], int numClues) {
    // Solving the mystery with Greedy Approach
    printf("Sherlock Holmes is analyzing the clues...\n");
    
    int totalImportance = 0;
    for (int i = 0; i < numClues; i++) {
        totalImportance += clues[i].importance;
    }

    printf("Total importance of clues: %d\n", totalImportance);
    
    // Picking the most important clues greedily
    printf("Selecting the clues in order of importance:\n");
    int selectedCount = 0;
    
    for (int i = 0; i < numClues; i++) {
        if (clues[i].importance > totalImportance / numClues) { // Average importance as threshold
            printf("Clue ID %d (Importance: %d) selected.\n", clues[i].clueID, clues[i].importance);
            totalImportance -= clues[i].importance;  // Reducing the remaining importance
            selectedCount++;
        }
    }

    if (selectedCount > 0) {
        printf("Selected %d clues that might lead to the solution of the mystery.\n", selectedCount);
    } else {
        printf("No significant clues were found to solve the mystery!\n");
    }
}

int main() {
    int numClues = 5; // Number of clues
    Clue clues[] = {
        {1, 80},  // Clue ID 1, Importance 80
        {2, 50},  // Clue ID 2, Importance 50
        {3, 90},  // Clue ID 3, Importance 90
        {4, 40},  // Clue ID 4, Importance 40
        {5, 70}   // Clue ID 5, Importance 70
    };

    // Sorting clues based on their importance
    qsort(clues, numClues, sizeof(Clue), compare);

    // Solving the mystery using greedy selection of clues
    solveMystery(clues, numClues);

    printf("The deductions must be precise if we are to catch the perpetrator!\n");
    return 0;
}