//Falcon-180B DATASET v1.0 Category: Database querying ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

struct word {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word *w1 = (struct word *)a;
    struct word *w2 = (struct word *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    char delim[] = ",.!?;:";
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *p;
        for (p = strtok(line, delim); p!= NULL; p = strtok(NULL, delim)) {
            strcpy(word, p);
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            if (num_words >= MAX_WORDS) {
                printf("Max number of words reached\n");
                break;
            }
            struct word *found_word = bsearch(word, words, num_words, sizeof(struct word), compare_words);
            if (found_word == NULL) {
                strcpy(found_word->word, word);
                found_word->count = 1;
                num_words++;
            } else {
                found_word->count++;
            }
        }
    }

    qsort(words, num_words, sizeof(struct word), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}