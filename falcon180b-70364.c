//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word *w1 = a;
    const struct word *w2 = b;

    return strcmp(w1->word, w2->word);
}

int main(void) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    struct word words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            strcpy(word, token);
            if (word_count >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
            struct word *found = bsearch(word, words, word_count, sizeof(struct word), compare_words);
            if (found == NULL) {
                strcpy(found->word, word);
                found->frequency = 1;
                word_count++;
            } else {
                found->frequency++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, word_count, sizeof(struct word), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}