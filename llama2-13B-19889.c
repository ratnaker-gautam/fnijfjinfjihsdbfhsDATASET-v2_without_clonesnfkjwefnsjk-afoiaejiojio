//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 50

// Function to reverse a string
void reverse_str(char *str) {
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
            // Found a duplicate, return the index of the first duplicate
            return i;
        }
    }

    // If no duplicates found, return -1
    return -1;
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 1; i < strlen(str); i++, j++) {
        if (str[i] == str[j]) {
            // Found a duplicate, remove the second occurrence
            temp = str[i];
            str[i] = str[j];
            str[j] = temp;
            j++;
        }
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";

    // Reverse the string
    reverse_str(str);
    printf("Reversed string: %s\n", str);

    // Find the first duplicate in the string
    int duplicate_index = find_duplicate(str);
    if (duplicate_index != -1) {
        printf("First duplicate found at index %d\n", duplicate_index);
    } else {
        printf("No duplicates found\n");
    }

    // Remove duplicates from the string
    remove_duplicates(str);
    printf("String after removing duplicates: %s\n", str);

    return 0;
}