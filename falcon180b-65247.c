//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word_frequency *word_a = (struct word_frequency *)a;
    struct word_frequency *word_b = (struct word_frequency *)b;

    return strcmp(word_a->word, word_b->word);
}

void print_word_frequencies(struct word_frequency *word_frequencies, int num_words) {
    qsort(word_frequencies, num_words, sizeof(struct word_frequency), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main() {
    char input_text[1000000];
    char word[MAX_WORD_LENGTH];
    int word_length;
    int num_words = 0;
    struct word_frequency word_frequencies[MAX_WORDS];

    printf("Enter the alien text to analyze:\n");
    fgets(input_text, sizeof(input_text), stdin);

    input_text[strcspn(input_text, "\n")] = '\0';

    for (char *token = strtok(input_text, " \t\r\n"); token!= NULL; token = strtok(NULL, " \t\r\n")) {
        strcpy(word, token);
        word_length = strlen(word);

        if (word_length > 0 && isalpha(word[0])) {
            num_words++;

            if (num_words == MAX_WORDS) {
                printf("Maximum number of words (%d) reached.\n", MAX_WORDS);
                break;
            }

            struct word_frequency *word_frequency = &word_frequencies[num_words - 1];
            strncpy(word_frequency->word, word, MAX_WORD_LENGTH - 1);
            word_frequency->word[MAX_WORD_LENGTH - 1] = '\0';
            word_frequency->frequency++;
        }
    }

    print_word_frequencies(word_frequencies, num_words);

    return 0;
}