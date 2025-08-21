//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 10
#define MAX_LIST_LENGTH 20

// Function to generate a scrambled word
void scramble_word(char *word) {
    int i, j;
    for (i = 0; i < strlen(word); i++) {
        j = rand() % strlen(word);
        char temp = word[i];
        word[i] = word[j];
        word[j] = temp;
    }
}

// Function to find the scrambled word in the list
int find_scrambled_word(char *list[], char *scrambled_word) {
    int i, j;
    for (i = 0; i < strlen(scrambled_word); i++) {
        for (j = 0; j < strlen(list[0]); j++) {
            if (list[0][j] == scrambled_word[i]) {
                // Found a matching character, check the next character
                if (i + 1 < strlen(scrambled_word) && list[0][j + 1] == scrambled_word[i + 1]) {
                    // Found a matching pair, check the next character
                    if (i + 2 < strlen(scrambled_word)) {
                        // Found a matching triplet, return the index of the word
                        return j;
                    }
                }
            }
        }
    }
    return -1;
}

int main() {
    char list[] = "candy crush cake cookie";
    char scrambled_word[] = "candy";

    // Scramble the word
    scramble_word(scrambled_word);

    // Find the scrambled word in the list
    int index = find_scrambled_word(list, scrambled_word);

    // Print the result
    if (index != -1) {
        printf("Found scrambled word %s at index %d\n", scrambled_word, index);
    } else {
        printf("Scrambled word not found in the list\n");
    }

    return 0;
}