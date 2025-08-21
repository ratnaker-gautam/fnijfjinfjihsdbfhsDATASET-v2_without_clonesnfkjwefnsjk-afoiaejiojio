//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1000

// Function to generate a random word
char *random_word(void) {
    char word[50];
    srand(time(NULL));
    int i, j;

    for (i = 0; i < 50; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    return word;
}

// Function to create a poem
void create_poem(char *poem[], int max_lines) {
    int i, j, k;
    char word1[50], word2[50];

    for (i = 0; i < max_lines; i++) {
        word1[0] = random_word();
        word2[0] = random_word();

        for (j = 1; j < 50; j++) {
            word1[j] = word1[j - 1] + 1;
            word2[j] = word2[j - 1] + 1;
        }

        // Check if the words are the same, if so, continue to next loop
        if (strcmp(word1, word2) == 0) {
            continue;
        }

        // Create a line of the poem
        sprintf(poem[i], "%s %s", word1, word2);

        // Print the line
        printf("%s\n", poem[i]);

        // Reset the words
        for (j = 0; j < 50; j++) {
            word1[j] = 'a';
            word2[j] = 'a';
        }
    }
}

int main(void) {
    char poem[50][MAX_LENGTH];
    int max_lines = 10;

    create_poem(poem, max_lines);

    return 0;
}