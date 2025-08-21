//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_freq {
    char word[MAX_WORD_LEN];
    int freq;
};

int compare_words(const void *a, const void *b) {
    struct word_freq *w1 = (struct word_freq *)a;
    struct word_freq *w2 = (struct word_freq *)b;

    return strcmp(w1->word, w2->word);
}

void print_word_freq(struct word_freq *word_freq, int num_words) {
    qsort(word_freq, num_words, sizeof(struct word_freq), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_freq[i].word, word_freq[i].freq);
    }
}

int main() {
    char text[MAX_WORDS][MAX_WORD_LEN];
    int num_words = 0;

    printf("Enter text to analyze: ");
    fgets(text[num_words], MAX_WORD_LEN, stdin);

    while (fgetc(stdin)!= '\n') {
        if (num_words >= MAX_WORDS) {
            printf("Error: Text is too long.\n");
            exit(1);
        }

        text[++num_words][0] = '\0';
        fgets(text[num_words], MAX_WORD_LEN, stdin);
    }

    struct word_freq word_freq[MAX_WORDS];
    memset(word_freq, 0, sizeof(word_freq));

    for (int i = 0; i < num_words; i++) {
        char *word = strtok(text[i], ",.?!;:");

        while (word!= NULL) {
            int len = strlen(word);

            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }

            strncpy(word_freq[i].word, word, len);
            word_freq[i].freq++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_freq(word_freq, num_words);

    return 0;
}