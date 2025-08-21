//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100

typedef struct {
    char *word;
    int count;
} Word;

int compare(const void *a, const void *b) {
    Word *wa = (Word *)a;
    Word *wb = (Word *)b;
    return wb->count - wa->count;
}

int main() {
    // Get the text from the user.
    char text[MAX_LENGTH];
    printf("Enter the text: ");
    fgets(text, MAX_LENGTH, stdin);
    
    // Tokenize the text.
    char *tokens[MAX_WORDS];
    int num_tokens = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    
    // Count the occurrences of each word.
    Word words[MAX_WORDS];
    int num_words = 0;
    for (int i = 0; i < num_tokens; i++) {
        int found = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(tokens[i], words[j].word) == 0) {
                words[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            words[num_words].word = tokens[i];
            words[num_words].count = 1;
            num_words++;
        }
    }
    
    // Sort the words by their frequency.
    qsort(words, num_words, sizeof(Word), compare);
    
    // Print the summary.
    printf("Summary: ");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i].word);
    }
    printf("\n");
    
    return 0;
}