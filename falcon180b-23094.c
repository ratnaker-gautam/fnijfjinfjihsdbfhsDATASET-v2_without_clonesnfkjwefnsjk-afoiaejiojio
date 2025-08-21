//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct sentence {
    char sentence[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words;
};

int compare_words(const void *a, const void *b) {
    struct word *w1 = (struct word *)a;
    struct word *w2 = (struct word *)b;
    return strcmp(w1->word, w2->word);
}

int count_words(const char *sentence, struct word words[]) {
    int count = 0;
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < count; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == count) {
            strcpy(words[count].word, word);
            words[count].count = 1;
            count++;
        }
        word = strtok(NULL, " ");
    }
    return count;
}

void print_word_counts(struct word words[], int num_words) {
    qsort(words, num_words, sizeof(struct word), compare_words);
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char sentence[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words = 0;
    printf("Enter a sentence: ");
    fgets(sentence[num_words], MAX_WORD_LENGTH, stdin);
    sentence[num_words][strcspn(sentence[num_words], "\n")] = '\0';
    num_words++;
    struct word words[MAX_WORDS];
    count_words(sentence[0], words);
    print_word_counts(words, count_words(sentence[0], words));
    return 0;
}