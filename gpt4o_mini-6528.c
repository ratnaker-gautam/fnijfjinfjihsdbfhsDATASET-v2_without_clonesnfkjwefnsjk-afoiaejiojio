//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 20

void surprise(int num) {
    switch (num % 5) {
        case 0:
            printf("Wow! Did you see that cool bouncing number?\n");
            break;
        case 1:
            printf("Boom! The numbers are feeling explosive today!\n");
            break;
        case 2:
            printf("Sizzle! The numbers are getting hot!\n");
            break;
        case 3:
            printf("Zap! Who knew sorting could be electrifying?\n");
            break;
        case 4:
            printf("Whoosh! Just like that, numbers are flying!\n");
            break;
    }
}

void print_array(int arr[], int size) {
    printf("Current array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int arr[], int size) {
    int i, j, temp;
    int swapped;

    for (i = 0; i < size - 1; i++) {
        swapped = 0;
        
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // surprise call when a swap is about to occur
                surprise(arr[j]);
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }

        print_array(arr, size);

        // If no two elements were swapped in the inner loop, then break
        if (swapped == 0) {
            break;
        }

        // Random intermission to add surprise
        if (i % 3 == 0) {
            printf("...taking a moment to appreciate the sorted magic...\n\n");
            sleep(1); // pauses the program for 1 second to build suspense
        }
    }
}

int main() {
    int arr[ARRAY_SIZE];
    
    srand(time(NULL));
    
    // Generate random numbers
    printf("Generating random numbers...\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100; // random numbers between 0 and 99
    }
    
    print_array(arr, ARRAY_SIZE);
    
    printf("Starting the sorting process...\n\n");
    bubble_sort(arr, ARRAY_SIZE);
    
    printf("Sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nFinished sorting with flair!\n");
    
    return 0;
}