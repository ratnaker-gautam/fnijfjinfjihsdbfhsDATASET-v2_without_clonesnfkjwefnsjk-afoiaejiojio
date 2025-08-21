//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

typedef struct Word {
    char word[MAX_WORDS];
    int frequency;
} Word;

Word words[MAX_WORDS];

char sentence[MAX_SENTENCE_LENGTH];

void analyze_sentence() {
    char *sentence_ptr = sentence;
    Word *word_ptr = words;

    while (sentence_ptr) {
        char word[MAX_WORDS];
        int word_length = 0;

        // Extract word
        while (!isspace(*sentence_ptr) && *sentence_ptr) {
            word[word_length] = *sentence_ptr;
            sentence_ptr++;
            word_length++;
        }

        word[word_length] = '\0';

        // Check if word already exists
        int found = 0;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].frequency++;
                found = 1;
            }
        }

        // If word not found, add it to the list
        if (!found) {
            strcpy(words[MAX_WORDS - 1].word, word);
            words[MAX_WORDS - 1].frequency = 1;
        }
    }
}

int main() {
    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentence
    analyze_sentence();

    // Print the words and their frequencies
    printf("Words in the sentence:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }

    return 0;
}