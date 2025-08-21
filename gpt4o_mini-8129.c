//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define ELEMENT_LENGTH 100

// Function Prototypes
void displayMenu();
void linearSearch(char arr[][ELEMENT_LENGTH], int size, char* searchTerm);
void binarySearch(char arr[][ELEMENT_LENGTH], int size, char* searchTerm);
int compareStrings(const void* a, const void* b);

int main() {
    char elements[MAX_ELEMENTS][ELEMENT_LENGTH];
    char input[ELEMENT_LENGTH];
    int elementCount = 0;
    int choice;

    printf("Welcome to the Search Algorithm Demo!\n");
    printf("Please enter up to %d elements (type 'done' to finish):\n", MAX_ELEMENTS);

    // Read elements from user
    while (elementCount < MAX_ELEMENTS) {
        printf("Enter element %d: ", elementCount + 1);
        fgets(input, ELEMENT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "done") == 0) {
            break;
        }

        strcpy(elements[elementCount], input);
        elementCount++;
    }

    // Displaying Menu
    do {
        displayMenu();
        printf("Select an option (1-%d): ", 3);
        scanf("%d", &choice);
        getchar(); // Clear the newline character left in the buffer

        switch (choice) {
            case 1:
                printf("You selected Linear Search.\n");
                printf("Enter the search term: ");
                fgets(input, ELEMENT_LENGTH, stdin);
                input[strcspn(input, "\n")] = 0; // Remove trailing newline
                linearSearch(elements, elementCount, input);
                break;
            case 2:
                printf("You selected Binary Search.\n");
                // Sort elements for binary search
                qsort(elements, elementCount, ELEMENT_LENGTH * sizeof(char), compareStrings);
                printf("Sorted elements for Binary Search:\n");
                for (int i = 0; i < elementCount; i++) {
                    printf("%s\n", elements[i]);
                }
                printf("Enter the search term: ");
                fgets(input, ELEMENT_LENGTH, stdin);
                input[strcspn(input, "\n")] = 0; // Remove trailing newline
                binarySearch(elements, elementCount, input);
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

void displayMenu() {
    printf("\n=== Search Algorithm Menu ===\n");
    printf("1. Linear Search\n");
    printf("2. Binary Search\n");
    printf("3. Exit\n");
}

void linearSearch(char arr[][ELEMENT_LENGTH], int size, char* searchTerm) {
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i], searchTerm) == 0) {
            printf("Element '%s' found at index %d.\n", searchTerm, i);
            found = 1;
        }
    }
    if (!found) {
        printf("Element '%s' not found in the list.\n", searchTerm);
    }
}

void binarySearch(char arr[][ELEMENT_LENGTH], int size, char* searchTerm) {
    int left = 0, right = size - 1;
    int mid;
    
    while (left <= right) {
        mid = left + (right - left) / 2;

        int cmpResult = strcmp(arr[mid], searchTerm);
        if (cmpResult == 0) {
            printf("Element '%s' found at index %d.\n", searchTerm, mid);
            return;
        }
        if (cmpResult < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    printf("Element '%s' not found in the list.\n", searchTerm);
}

int compareStrings(const void* a, const void* b) {
    return strcmp(*(const char**)a, *(const char**)b);
}