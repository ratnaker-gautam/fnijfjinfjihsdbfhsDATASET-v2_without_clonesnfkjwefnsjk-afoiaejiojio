//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to compare two strings
int compareStrings(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int minLen = (len1 < len2)? len1 : len2;
    for (int i = 0; i < minLen; i++) {
        if (str1[i]!= str2[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to search for a string in an array of strings
int searchString(char *arr[], int size, char *str) {
    for (int i = 0; i < size; i++) {
        if (compareStrings(arr[i], str)) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Initialize an array of strings
    char *arr[MAX_SIZE];
    int size = 0;

    // Add strings to the array
    arr[size++] = "apple";
    arr[size++] = "banana";
    arr[size++] = "cherry";
    arr[size++] = "date";
    arr[size++] = "elderberry";
    arr[size++] = "fig";
    arr[size++] = "grape";
    arr[size++] = "honeydew";
    arr[size++] = "kiwi";
    arr[size++] = "lemon";

    // Sort the array
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (compareStrings(arr[i], arr[j]) > 0) {
                char *temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Prompt the user to enter a string to search for
    char str[MAX_SIZE];
    printf("Enter a string to search for: ");
    scanf("%s", str);

    // Search for the string in the array
    int index = searchString(arr, size, str);

    // Print the result
    if (index == -1) {
        printf("String not found in array.\n");
    } else {
        printf("String found at index %d.\n", index);
    }

    return 0;
}