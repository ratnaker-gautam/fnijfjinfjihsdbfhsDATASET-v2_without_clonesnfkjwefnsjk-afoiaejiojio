//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define arrays of random numbers for each column and row of the bingo card
    int columns[5] = {1, 2, 3, 4, 5};
    int rows[5] = {1, 2, 3, 4, 5};
    int bingo_card[25] = {0};
    
    // Generate random numbers for each column and row
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            bingo_card[i * 5 + j] = rand() % 10 + 1;
        }
    }
    
    // Print the bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", bingo_card[i * 5 + j]);
        }
        printf("\n");
    }
    
    // Define the caller's list of numbers
    int caller_numbers[25] = {0};
    
    // Generate random numbers for the caller's list
    for (int i = 0; i < 25; i++) {
        caller_numbers[i] = rand() % 10 + 1;
    }
    
    // Print the caller's list of numbers
    printf("Caller's List:\n");
    for (int i = 0; i < 25; i++) {
        printf("%d ", caller_numbers[i]);
    }
    
    // Check for bingo
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (bingo_card[i * 5 + j] == caller_numbers[i * 5 + j]) {
                printf("Bingo!\n");
                return 0;
            }
        }
    }
    
    printf("No Bingo.\n");
    
    return 0;
}