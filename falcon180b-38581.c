//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10
#define MAX_SENTENCE_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    srand(time(NULL));

    char input_sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(input_sentence, MAX_SENTENCE_LENGTH, stdin);

    char* words[MAX_WORDS];
    int num_words = 0;
    char* current_word = strtok(input_sentence, " ");
    while (current_word!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words in sentence.\n");
            return 1;
        }
        words[num_words] = current_word;
        num_words++;
        current_word = strtok(NULL, " ");
    }

    WordFrequency frequencies[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        frequencies[i].word[0] = '\0';
        frequencies[i].count = 0;
    }

    for (int i = 0; i < num_words; i++) {
        char* word = words[i];
        int word_length = strlen(word);
        if (word_length > MAX_WORD_LENGTH) {
            printf("Error: Word \"%s\" is too long.\n", word);
            return 1;
        }
        strncpy(frequencies[i].word, word, MAX_WORD_LENGTH);
        frequencies[i].count++;
    }

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }

    return 0;
}