//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a string
#define MAX_LEN 100

// Function to check if a string contains only alphabets
int isAlpha(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isalpha(str[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to reverse a string
void reverseString(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char input[MAX_LEN];
    char reversed[MAX_LEN];

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LEN, stdin);

    // Remove the newline character from the input string
    input[strcspn(input, "\n")] = '\0';

    // Check if the input string contains only alphabets
    if (!isAlpha(input)) {
        printf("Error: Input string contains non-alphabetic characters.\n");
        return 1;
    }

    // Reverse the input string
    reverseString(input);

    // Print the reversed string
    printf("Reversed string: %s\n", input);

    return 0;
}