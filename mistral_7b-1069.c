//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to print array in funny style
void print_array(char arr[], int size) {
    printf("Ladies and gentlemen, welcome to the circus!\n");
    printf("Behold, the magnificent array of size %d!\n", size);
    printf("Let's introduce each element one by one, with great fanfare!\n");
    for (int i = 0; i < size; i++) {
        printf("Element %d: %c\n", i, arr[i]);
    }
}

// Function to search for an element using C Searching algorithm
int c_search(char arr[], int size, char x) {
    int start = 0;
    int end = size - 1;
    int mid;
    while (start <= end) {
        mid = (start + end) / 2;
        if (arr[mid] == x) {
            printf("Hurray! We found %c at position %d!\n", x, mid + 1);
            return mid + 1;
        }
        if (arr[mid] < x) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }
    printf("Oh no! %c was not found in the array!\n", x);
    return -1;
}

int main() {
    // Seed the random number generator for reproducible results
    srand(time(NULL));

    // Generate a random array of size 10
    char arr[10];
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 26 + 'A';
    }

    // Print the array in a funny style
    print_array(arr, 10);

    // Generate a random character to search for
    char x = rand() % 26 + 'A';

    // Perform C Searching algorithm to find the character
    int index = c_search(arr, 10, x);

    // Print the result
    if (index > 0) {
        printf("Search completed successfully!\n");
    } else {
        printf("Search failed. Better luck next time!\n");
    }

    return 0;
}