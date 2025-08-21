//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;
    return word2->count - word1->count; // Descending order
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void summarize_text(const char *text) {
    WordCount words[MAX_WORDS] = {0};
    int total_words = 0;

    char *token = strtok(strdup(text), " ,.!?;:");
    while (token != NULL) {
        to_lowercase(token);
        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < total_words; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        // If it is a new word, add it to the list
        if (!found && total_words < MAX_WORDS) {
            strncpy(words[total_words].word, token, MAX_WORD_LEN);
            words[total_words].count = 1;
            total_words++;
        }
        token = strtok(NULL, " ,.!?;:");
    }

    // Sort the words by frequency
    qsort(words, total_words, sizeof(WordCount), compare);

    // Output the summary
    printf("In fair Verona, where we lay our scene,\n");
    printf("The words of passion, in their count, glean;\n\n");
    printf("Here dost we find the fairest of them all:\n");
    for (int i = 0; i < (total_words < 10 ? total_words : 10); i++) {
        if (words[i].count > 1) {
            printf("'%s' with presence of %d, a trumpet's call.\n", words[i].word, words[i].count);
        }
    }
    printf("\nThus reason dost prevail o'er mere delight,\n");
    printf("A summary crafted in the soft moonlight.\n");
}

int main() {
    char text[4096];

    printf("Enter the text you desire to summarize:\n");
    
    // Read multi-line input until EOF (Ctrl+D)
    while (fgets(text, sizeof(text), stdin)) {
        summarize_text(text);
    }

    return 0;
}