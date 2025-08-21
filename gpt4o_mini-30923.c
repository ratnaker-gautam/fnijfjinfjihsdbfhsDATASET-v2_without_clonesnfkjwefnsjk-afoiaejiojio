//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100

// A function that creates a lot of randomized data just like my last family reunion!
void generateNumbers(int *arr, int size) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Numbers from 0 to 999, just like my Aunt Betty's recipes!
    }
}

// A function to print the current state of the array, sort of like showing off your new shoes
void printArray(int *arr, int size) {
    printf("Current array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// A simple Bubble Sort, because who doesn’t love some bubbly water with their sort?
void bubbleSort(int *arr, int size) {
    printf("Initiating Bubble Sort... because we like to be bubbly!\n");
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swapping to keep the array as tidy as your socks drawer!
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                printf("Swapping %d and %d... oh my, what a scandal!\n", arr[j], arr[j + 1]);
            }
        }
        printArray(arr, size); // Show the updated array after each pass, like a reality show recap.
    }
    printf("Bubble Sort finished successfully! Your numbers are now as sorted as my cat's schedule!\n");
}

// The main function, where the magic happens (or confusion, sometimes both)
int main() {
    int numbers[MAX_NUMBERS];

    printf("Welcome to the Great Sorting Adventure!\n");
    printf("We will generate %d random numbers for you to sort! Hold onto your hats!\n", MAX_NUMBERS);

    generateNumbers(numbers, MAX_NUMBERS);
    printArray(numbers, MAX_NUMBERS); // Initial state of the array to show how messy it is

    bubbleSort(numbers, MAX_NUMBERS);

    printf("Final sorted array: ");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\nNow they are as organized as my sock drawer... which is a low bar, but we try!\n");

    return 0;
}