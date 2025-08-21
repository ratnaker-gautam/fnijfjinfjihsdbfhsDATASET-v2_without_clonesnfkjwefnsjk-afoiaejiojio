//Falcon-180B DATASET v1.0 Category: Error handling ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int size = 0;
    int choice;

    // Initialize the array with some values
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = i * 2;
    }

    do {
        printf("Enter your choice:\n");
        printf("1. Add an element to the array\n");
        printf("2. Remove an element from the array\n");
        printf("3. Display the array\n");
        printf("4. Display the size of the array\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (size == MAX_SIZE) {
                    printf("Error: Array is full!\n");
                } else {
                    printf("Enter the element to add:\n");
                    scanf("%d", &arr[size]);
                    size++;
                    printf("Element added successfully!\n");
                }
                break;
            case 2:
                if (size == 0) {
                    printf("Error: Array is empty!\n");
                } else {
                    printf("Enter the element to remove:\n");
                    scanf("%d", &arr[size - 1]);
                    for (int i = size - 1; i >= 0; i--) {
                        arr[i] = arr[i - 1];
                    }
                    size--;
                    printf("Element removed successfully!\n");
                }
                break;
            case 3:
                printf("The array is:\n");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\n");
                break;
            case 4:
                printf("The size of the array is: %d\n", size);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 5);

    return 0;
}