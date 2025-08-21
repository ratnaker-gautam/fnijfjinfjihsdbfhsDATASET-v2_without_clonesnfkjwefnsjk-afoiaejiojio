//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find the first duplicate in a string
int find_duplicate(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 1; i < strlen(str); i++, j++) {
        if (str[i] == str[j]) {
            // Found a duplicate, return its index
            return j;
        }
    }

    // No duplicates found
    return -1;
}

int main() {
    char str[50];

    // Example usage of the reverse_string and find_duplicate functions
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Reverse the string
    reverse_string(str);

    // Find the first duplicate in the reversed string
    int duplicate = find_duplicate(str);

    if (duplicate != -1) {
        // Print the index of the first duplicate
        printf("The first duplicate is at index %d\n", duplicate);
    } else {
        // Print a message if no duplicates were found
        printf("No duplicates found\n");
    }

    return 0;
}