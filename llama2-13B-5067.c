//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    // Calculate the length of the string
    j = strlen(str) - 1;

    // Reverse the string
    for (i = 0; i < j; i++) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        j--;
    }
}

// Function to sort a string alphabetically
void sort_string(char *str) {
    int i, j, min_idx;
    char min_char;

    // Calculate the length of the string
    j = strlen(str) - 1;

    // Find the minimum character index
    min_idx = 0;
    for (i = 1; i < j; i++) {
        if (str[i] < str[min_idx]) {
            min_idx = i;
        }
    }

    // Swap the characters
    min_char = str[min_idx];
    str[min_idx] = str[0];
    str[0] = min_char;

    // Recursively sort the remaining characters
    sort_string(str + 1);
}

int main() {
    char str[MAX_LENGTH];

    // Ask the user for a string
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the string
    reverse_string(str);

    // Sort the string alphabetically
    sort_string(str);

    // Print the sorted string
    printf("The sorted string is: %s\n", str);

    return 0;
}