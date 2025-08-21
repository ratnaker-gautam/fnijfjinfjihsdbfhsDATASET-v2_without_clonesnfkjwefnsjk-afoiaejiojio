//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to sort an array of strings based on the length of the strings
void sort_strings(char** arr, int len) {
    int i, j, min_idx;

    // Step 1: Find the minimum index of the array
    min_idx = 0;
    for (i = 1; i < len; i++) {
        if (strlen(arr[i]) < strlen(arr[min_idx])) {
            min_idx = i;
        }
    }

    // Step 2: Swap the first and last elements of the array
    swap(arr[0], arr[min_idx]);

    // Step 3: Repeat steps 1 and 2 until the end of the array is reached
    for (i = 1; i < len - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < len; j++) {
            if (strlen(arr[j]) < strlen(arr[min_idx])) {
                min_idx = j;
            }
        }
        swap(arr[i], arr[min_idx]);
    }
}

// Function to swap two strings
void swap(char* a, char* b) {
    char temp[strlen(a)];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

int main() {
    char arr[MAX_LENGTH][100];
    int len = 0;

    // Read the array of strings from the user
    printf("Enter the array of strings:\n");
    for (int i = 0; i < MAX_LENGTH; i++) {
        printf("String %d: ", i + 1);
        fgets(arr[i], 100, stdin);
        len++;
    }

    // Sort the array of strings based on the length of the strings
    sort_strings(arr, len);

    // Print the sorted array of strings
    for (int i = 0; i < len; i++) {
        printf("%s\n", arr[i]);
    }

    return 0;
}