//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 42

// Function to search for a word in an array of strings
void search_word(char *arr[], int size, char *word) {
    int i, j, k;
    char temp[MAX_LENGTH];

    // Initialize the search index
    i = j = k = 0;

    // Loop through the array of strings
    for (i = 0; i < size; i++) {
        // Check if the current string is the word we're looking for
        if (strcmp(arr[i], word) == 0) {
            // If it is, print the index of the word and the current string
            printf("Found %s at index %d\n", word, i);
            break;
        }

        // If the current string is longer than the word we're looking for,
        //  check if the word is contained within the current string
        if (strlen(arr[i]) > strlen(word)) {
            // Check if the word is contained within the current string
            for (j = 0; j < strlen(word); j++) {
                // Check if the word is present in the current string
                if (arr[i][j] != word[j]) break;
            }

            // If the word is contained within the current string,
            //  print the index of the word and the current string
            if (j == strlen(word)) {
                printf("Found %s as a substring of %s at index %d\n", word, arr[i], i);
            }
        }
    }
}

int main() {
    char arr[5][MAX_LENGTH] = {
        "The quick brown fox jumps over the lazy dog",
        "The fast and furious fox runs quickly through the forest",
        "The fox is a sly and cunning animal",
        "The fox jumps high and catches the rabbit",
        "The fox and the rabbit become fast friends"
    };

    int size = sizeof(arr) / sizeof(arr[0]);
    char word[MAX_LENGTH] = "fox";

    search_word(arr, size, word);

    return 0;
}