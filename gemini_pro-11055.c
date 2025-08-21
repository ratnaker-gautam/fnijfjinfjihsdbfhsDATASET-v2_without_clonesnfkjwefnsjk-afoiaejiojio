//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

typedef struct {
    char* word;
    int count;
} word_count_pair;

int compare_word_count_pairs(const void* a, const void* b) {
    const word_count_pair* pair1 = (const word_count_pair*)a;
    const word_count_pair* pair2 = (const word_count_pair*)b;

    if (pair1->count > pair2->count) {
        return -1;
    } else if (pair1->count < pair2->count) {
        return 1;
    } else {
        return strcmp(pair1->word, pair2->word);
    }
}

int main() {
    // Read the input text from standard input.
    char* text = NULL;
    size_t len = 0;
    getline(&text, &len, stdin);

    // Tokenize the text into words.
    char* tokens[MAX_WORDS];
    int num_tokens = 0;
    char* token = strtok(text, " \t\n\r\f\v");
    while (token != NULL && num_tokens < MAX_WORDS) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " \t\n\r\f\v");
    }

    // Count the frequency of each word.
    word_count_pair word_counts[MAX_WORDS];
    for (int i = 0; i < num_tokens; i++) {
        int index = -1;
        for (int j = 0; j < num_tokens; j++) {
            if (strcmp(tokens[i], word_counts[j].word) == 0) {
                index = j;
                break;
            }
        }

        if (index == -1) {
            word_counts[num_tokens].word = tokens[i];
            word_counts[num_tokens].count = 1;
            num_tokens++;
        } else {
            word_counts[index].count++;
        }
    }

    // Sort the word counts in descending order of frequency.
    qsort(word_counts, num_tokens, sizeof(word_count_pair), compare_word_count_pairs);

    // Print the top 10 most frequent words.
    printf("The top 10 most frequent words are:\n");
    for (int i = 0; i < (num_tokens > 10 ? 10 : num_tokens); i++) {
        printf("%s : %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the allocated memory.
    free(text);
    for (int i = 0; i < num_tokens; i++) {
        free(word_counts[i].word);
    }

    return 0;
}