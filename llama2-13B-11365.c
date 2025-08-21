//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define SEARCH_LENGTH 50

// Structure to hold the search parameters
typedef struct {
    char *word;
    int start;
    int end;
} search_params;

// Function to perform the search
int search(char *arr, int len, char *word) {
    int i, j, k;
    int found = 0;

    // Start by finding the first occurrence of the word
    for (i = 0; i < len; i++) {
        if (arr[i] == word[0]) {
            j = 1;
            k = 0;
            while (j < strlen(word) && k < len) {
                if (arr[k] != word[j]) {
                    k++;
                } else {
                    j++;
                }
            }
            if (j == strlen(word)) {
                found = 1;
                break;
            }
        }
    }

    // If the word was not found, search backwards
    if (!found) {
        for (i = len - 1; i >= 0; i--) {
            if (arr[i] == word[0]) {
                j = 1;
                k = 0;
                while (j < strlen(word) && k < len) {
                    if (arr[k] != word[j]) {
                        k++;
                    } else {
                        j++;
                    }
                }
                if (j == strlen(word)) {
                    found = 1;
                    break;
                }
            }
        }
    }

    return found;
}

// Function to search for a word in a string
int main() {
    char arr[MAX_LENGTH] = "The quick brown fox jumps over the lazy dog";
    char word[] = "fox";
    int len = strlen(arr);
    search_params params;

    // Set the search parameters
    params.word = word;
    params.start = 0;
    params.end = len - 1;

    // Perform the search
    if (search(arr, len, word)) {
        printf("Found the word %s at position %d\n", word, params.start);
    } else {
        printf("Did not find the word %s\n", word);
    }

    return 0;
}