//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // create an array of 8 random numbers
    int numbers[8] = {0};
    for (int i = 0; i < 8; i++) {
        numbers[i] = rand() % 10;
    }
    
    // print the array
    printf("Player 1: ");
    for (int i = 0; i < 8; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    
    // create a copy of the array
    int copy[8] = {0};
    for (int i = 0; i < 8; i++) {
        copy[i] = numbers[i];
    }
    
    // sort the array
    for (int i = 0; i < 7; i++) {
        for (int j = i + 1; j < 8; j++) {
            if (copy[i] > copy[j]) {
                int temp = copy[i];
                copy[i] = copy[j];
                copy[j] = temp;
            }
        }
    }
    
    // print the sorted array
    printf("Player 2: ");
    for (int i = 0; i < 8; i++) {
        printf("%d ", copy[i]);
    }
    printf("\n");
    
    // check if the arrays are the same
    for (int i = 0; i < 8; i++) {
        if (numbers[i]!= copy[i]) {
            printf("Game over. Player 2 wins!\n");
            return 0;
        }
    }
    
    // if the arrays are the same, print a tie
    printf("Game over. It's a tie!\n");
    return 0;
}