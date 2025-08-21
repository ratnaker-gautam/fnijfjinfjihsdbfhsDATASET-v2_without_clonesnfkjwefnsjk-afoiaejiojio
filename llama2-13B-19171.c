//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum length of the input string
#define MAX_LENGTH 100

// Define the array of words to search for
char words[5][20] = {
    "hello", "world", "cats", "dogs", "elephants"
};

// Function to search for a word in a string
int search_word(char *str, char *word) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        for (j = 0; j < strlen(word); j++) {
            if (str[i] == word[j]) {
                // Found a match!
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    // Get the input string from the user
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Check if the input string is empty
    if (strlen(str) == 0) {
        printf("Error: Please enter a non-empty string.\n");
        return 1;
    }

    // Search for each word in the array
    for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        if (search_word(str, words[i])) {
            printf("Found %s in the string.\n", words[i]);
        } else {
            printf("Did not find %s in the string.\n", words[i]);
        }
    }

    return 0;
}