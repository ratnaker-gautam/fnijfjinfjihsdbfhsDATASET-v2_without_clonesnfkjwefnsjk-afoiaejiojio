//Code Llama-13B DATASET v1.0 Category: Game ; Style: puzzling
// A puzzling game program in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print a 2D array
void printArray(int arr[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is present in a 2D array
int isPresent(int arr[3][3], int num) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (arr[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to swap two numbers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to generate a random number
int randomNum(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to shuffle a 2D array
void shuffleArray(int arr[3][3]) {
    int i, j, temp;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            temp = arr[i][j];
            arr[i][j] = arr[randomNum(0, 2)][randomNum(0, 2)];
            arr[randomNum(0, 2)][randomNum(0, 2)] = temp;
        }
    }
}

// Main function
int main() {
    int arr[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    printArray(arr);

    // Shuffle the array
    shuffleArray(arr);
    printArray(arr);

    // Check if the number 5 is present in the array
    if (isPresent(arr, 5)) {
        printf("The number 5 is present in the array.\n");
    } else {
        printf("The number 5 is not present in the array.\n");
    }

    // Swap two numbers in the array
    swap(&arr[1][1], &arr[1][2]);
    printArray(arr);

    return 0;
}