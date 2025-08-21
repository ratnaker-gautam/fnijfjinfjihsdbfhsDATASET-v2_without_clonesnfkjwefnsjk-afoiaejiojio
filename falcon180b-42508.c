//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word_frequency *word_a = a;
    const struct word_frequency *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

void count_words(char *text, int text_length, struct word_frequency *word_frequency, int max_words) {
    char word[MAX_WORD_LENGTH];
    int word_length;
    int i;

    for (i = 0; i < max_words; i++) {
        word_frequency[i].frequency = 0;
        word_frequency[i].word[0] = '\0';
    }

    word_length = 0;
    while (word_length < MAX_WORD_LENGTH && text_length > 0) {
        if (isalnum(text[0])) {
            word[word_length++] = tolower(text[0]);
            text++;
            text_length--;
        } else {
            word[word_length] = '\0';
            word_frequency[i].frequency++;
            word_length = 0;
        }
    }

    qsort(word_frequency, max_words, sizeof(struct word_frequency), compare_words);
}

int main() {
    char text[100000];
    int text_length;

    printf("Enter the text to analyze: ");
    fgets(text, sizeof(text), stdin);
    text_length = strlen(text);

    struct word_frequency word_frequency[100];

    count_words(text, text_length, word_frequency, 100);

    printf("Word\tFrequency\n");
    for (int i = 0; i < 100; i++) {
        if (word_frequency[i].frequency > 0) {
            printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].frequency);
        }
    }

    return 0;
}