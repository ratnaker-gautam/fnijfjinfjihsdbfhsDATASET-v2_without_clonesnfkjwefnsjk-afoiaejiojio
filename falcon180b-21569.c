//Falcon-180B DATASET v1.0 Category: Error handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int size = 0;
    char choice;

    // Initialize array with random values
    for(int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Display array
    printf("Initial array:\n");
    for(int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Loop for user choices
    do {
        printf("\nEnter your choice:\n");
        printf("1. Sort array in ascending order\n");
        printf("2. Sort array in descending order\n");
        printf("3. Exit\n");
        scanf("%c", &choice);

        // Handle invalid choice
        if(choice!= '1' && choice!= '2' && choice!= '3') {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        switch(choice) {
            case '1':
                // Sort array in ascending order
                for(int i = 0; i < MAX_SIZE-1; i++) {
                    for(int j = i+1; j < MAX_SIZE; j++) {
                        if(arr[i] > arr[j]) {
                            int temp = arr[i];
                            arr[i] = arr[j];
                            arr[j] = temp;
                        }
                    }
                }
                printf("Sorted array in ascending order:\n");
                for(int i = 0; i < MAX_SIZE; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\n");
                break;

            case '2':
                // Sort array in descending order
                for(int i = 0; i < MAX_SIZE-1; i++) {
                    for(int j = i+1; j < MAX_SIZE; j++) {
                        if(arr[i] < arr[j]) {
                            int temp = arr[i];
                            arr[i] = arr[j];
                            arr[j] = temp;
                        }
                    }
                }
                printf("Sorted array in descending order:\n");
                for(int i = 0; i < MAX_SIZE; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\n");
                break;

            case '3':
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice!= '3');

    return 0;
}