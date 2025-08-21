//Falcon-180B DATASET v1.0 Category: Educational ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_sentence(char* sentence, int length) {
    printf("Enter a sentence (maximum %d characters): ", length);
    fgets(sentence, length, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
}

int is_word(char* word) {
    int length = strlen(word);
    if (length == 0 ||!isalpha(word[0])) {
        return 0;
    }
    for (int i = 1; i < length; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

void count_words(char* sentence, int length, WordFrequency* frequencies, int num_words) {
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (is_word(token)) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(frequencies[i].word, token) == 0) {
                    frequencies[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                frequencies[num_words].word[0] = '\0';
                strncat(frequencies[num_words].word, token, MAX_WORD_LENGTH - 1);
                frequencies[num_words].count = 1;
                num_words++;
            }
        }
        token = strtok(NULL, " ");
    }
}

void print_frequencies(WordFrequency* frequencies, int num_words) {
    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        if (frequencies[i].word[0]!= '\0') {
            printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    int num_words = 0;

    printf("Enter a sentence: ");
    read_sentence(sentence, MAX_SENTENCE_LENGTH);

    count_words(sentence, strlen(sentence), frequencies, num_words);

    print_frequencies(frequencies, num_words);

    return 0;
}