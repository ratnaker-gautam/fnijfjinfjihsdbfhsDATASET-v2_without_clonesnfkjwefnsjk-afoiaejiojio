//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX 100

// Define a struct to represent our puzzle pieces
struct puzzle_piece {
    char letter;
    int weight;
};

// Function to exchange two pieces
void exchange(struct puzzle_piece *piece1, struct puzzle_piece *piece2) {
    struct puzzle_piece temp = *piece1;
    *piece1 = *piece2;
    *piece2 = temp;
}

// Function to compare two pieces based on their weight
int cmp_weight(const void *ptr1, const void *ptr2) {
    struct puzzle_piece *piece1 = ptr1;
    struct puzzle_piece *piece2 = ptr2;
    return piece1->weight - piece2->weight;
}

// Function to sort the puzzle pieces
void sort_puzzle(struct puzzle_piece pieces[SORT_MAX]) {
    qsort(pieces, SORT_MAX, sizeof(struct puzzle_piece), cmp_weight);
}

int main() {
    struct puzzle_piece pieces[SORT_MAX] = {
        {'A', 1},
        {'B', 2},
        {'C', 3},
        {'D', 4},
        {'E', 5},
        {'F', 6},
        {'G', 7},
        {'H', 8},
        {'I', 9},
        {'J', 10}
    };

    // Shuffle the pieces
    for (int i = 0; i < SORT_MAX; i++) {
        exchange(&pieces[i], &pieces[rand() % SORT_MAX]);
    }

    // Sort the pieces
    sort_puzzle(pieces);

    // Print the sorted puzzle
    for (int i = 0; i < SORT_MAX; i++) {
        printf("%c (%d)\n", pieces[i].letter, pieces[i].weight);
    }

    return 0;
}