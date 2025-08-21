//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000

int main() {
    char sentence[MAX_SENTENCE_LEN];
    char words[MAX_WORD_LEN][MAX_WORD_LEN];
    int num_words = 0;
    int num_unique_words = 0;
    int word_count[MAX_WORD_LEN] = {0};

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);

    int len = strlen(sentence);
    char *ptr = sentence;

    while (*ptr!= '\0') {
        if (isalpha(*ptr)) {
            strncpy(words[num_words], ptr, MAX_WORD_LEN - 1);
            words[num_words][MAX_WORD_LEN - 1] = '\0';
            num_words++;
        }
        ptr++;
    }

    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                word_count[i]++;
            }
        }
    }

    for (int i = 0; i < num_words; i++) {
        if (word_count[i] == 1) {
            num_unique_words++;
        }
    }

    printf("Word Count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i], word_count[i]);
    }

    printf("Unique Word Count: %d\n", num_unique_words);

    return 0;
}