//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Read input string
    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert to lowercase
    for (i = 0; input[i]; i++) {
        input[i] = tolower(input[i]);
    }

    // Count words
    word = strtok(input, " ");
    while (word!= NULL) {
        for (j = 0; j < num_words; j++) {
            if (strcmp(word, word_counts[j].word) == 0) {
                word_counts[j].count++;
                break;
            }
        }
        if (j == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many unique words\n");
                return 1;
            }
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
        }
        word = strtok(NULL, " ");
    }

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}