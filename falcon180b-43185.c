//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100000

struct word_count {
    char *word;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *)a;
    struct word_count *word_b = (struct word_count *)b;

    return strcmp(word_a->word, word_b->word);
}

void count_words(char *text) {
    char *word = strtok(text, ",.!?;:\"'");
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (word!= NULL) {
        if (num_words == MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }

        int len = strlen(word);
        if (len > 0 && isalpha(word[0])) {
            struct word_count *found_word = NULL;

            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    found_word = &words[i];
                    break;
                }
            }

            if (found_word == NULL) {
                found_word = &words[num_words++];
                strcpy(found_word->word, word);
                found_word->count = 1;
            } else {
                found_word->count++;
            }
        }

        word = strtok(NULL, ",.!?;:\"'");
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[1000000];

    printf("Enter text to count words:\n");
    fgets(text, sizeof(text), stdin);

    count_words(text);

    return 0;
}