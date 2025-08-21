//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wa = (const Word *)a;
    const Word *wb = (const Word *)b;
    return strcmp(wa->word, wb->word);
}

int main() {
    // Read the input text from the standard input.
    char *text = NULL;
    size_t text_length = 0;
    getline(&text, &text_length, stdin);

    // Tokenize the text into words.
    char *words[MAX_WORDS];
    int num_words = 0;
    char *token = strtok(text, " ,;:.!?\n\r\t");
    while (token != NULL) {
        if (num_words < MAX_WORDS) {
            words[num_words] = token;
            num_words++;
        }
        token = strtok(NULL, " ,;:.!?\n\r\t");
    }

    // Convert the words to lowercase.
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; words[i][j] != '\0'; j++) {
            words[i][j] = tolower(words[i][j]);
        }
    }

    // Count the frequency of each word.
    Word word_counts[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        int found = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], word_counts[j].word) == 0) {
                word_counts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            word_counts[num_words].word = words[i];
            word_counts[num_words].count = 1;
            num_words++;
        }
    }

    // Sort the word counts in descending order.
    qsort(word_counts, num_words, sizeof(Word), compareWords);

    // Print the word counts to the standard output.
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the allocated memory.
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }
    free(text);

    return 0;
}