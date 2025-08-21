//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The suspects
int suspects[] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'
};
// The number of suspects
int num_suspects = sizeof(suspects) / sizeof(int);

// The clues
char clues[10][10] = {
    "The murderer is male.",
    "The murderer is not tall.",
    "The murderer is not blonde.",
    "The murderer is not wearing a hat.",
    "The murderer is not smoking a pipe.",
    "The murderer is not drinking tea.",
    "The murderer is not reading a book.",
    "The murderer is not writing a letter.",
    "The murderer is not playing the piano.",
    "The murderer is not singing."
};
// The number of clues
int num_clues = sizeof(clues) / sizeof(char*);

// The suspects' profiles
char profiles[10][10] = {
    "male tall blonde hat pipe tea book",
    "female not tall blonde hat pipe tea book",
    "male not tall not blonde not hat pipe tea book",
    "female not tall not blonde hat pipe tea book",
    "male not tall not blonde not hat not pipe tea book",
    "female not tall not blonde not hat not pipe tea book",
    "male not tall not blonde not hat not pipe not tea book",
    "female not tall not blonde not hat not pipe not tea book",
    "male not tall not blonde not hat not pipe not tea not book",
    "female not tall not blonde not hat not pipe not tea not book"
};

// The function to compare two suspects
int compare_suspects(const void* a, const void* b) {
    return *(char*)a - *(char*)b;
}

// The function to print the suspects
void print_suspects(int* suspects, int num_suspects) {
    for (int i = 0; i < num_suspects; i++) {
        printf("%c ", suspects[i]);
    }
    printf("\n");
}

int main() {
    // Sort the suspects by name
    qsort(suspects, num_suspects, sizeof(int), compare_suspects);

    // Print the sorted suspects
    printf("The sorted suspects are: ");
    print_suspects(suspects, num_suspects);

    // Eliminate the suspects that do not match the clues
    for (int i = 0; i < num_clues; i++) {
        for (int j = 0; j < num_suspects; j++) {
            if (strstr(profiles[suspects[j] - 'A'], clues[i]) != NULL) {
                suspects[j] = -1;
            }
        }
    }

    // Print the remaining suspects
    printf("The remaining suspects are: ");
    print_suspects(suspects, num_suspects);

    return 0;
}