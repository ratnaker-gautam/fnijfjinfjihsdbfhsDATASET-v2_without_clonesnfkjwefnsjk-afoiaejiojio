//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 20
#define MAX_SENTENCE_LENGTH 50

typedef struct {
    char word[50];
    int frequency;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    if (num_words < MAX_WORDS) {
        strcpy(words[num_words].word, word);
        words[num_words].frequency = 1;
        num_words++;
    }
}

void print_stats() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%d. %s (%d)\n", i + 1, words[i].word, words[i].frequency);
    }
}

int main() {
    srand(time(NULL));

    char sentence[MAX_SENTENCE_LENGTH];
    char word[50];
    int num_sentences = 0;

    while (1) {
        // Generate a sentence
        for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
            sentence[i] = 'a' + (rand() % 26);
        }

        // Add words to the dictionary
        for (int i = 0; i < strlen(sentence); i++) {
            add_word(sentence + i);
        }

        // Print stats
        print_stats();

        // Ask the user if they want to continue
        printf("Do you want to continue? (y/n): ");
        char response = getchar();
        if (response == 'n') break;
    }

    return 0;
}