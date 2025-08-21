//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LEN 20

typedef struct {
    char word[WORD_LEN];
    int count;
} Word;

void init_words(Word* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int compare_ignore_case(const void* a, const void* b) {
    const char* s1 = *(const char**)a;
    const char* s2 = *(const char**)b;
    return strcasecmp(s1, s2);
}

int main() {
    FILE* file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    char line[100];
    Word words[MAX_WORDS];
    init_words(words);

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            Word* w = bsearch(word, words, MAX_WORDS, sizeof(Word), compare_ignore_case);
            if (w == NULL) {
                Word new_word = {.word = word,.count = 1 };
                qsort(words, MAX_WORDS, sizeof(Word), compare_ignore_case);
                strcpy(words[MAX_WORDS - 1].word, word);
                words[MAX_WORDS - 1].count = 1;
            } else {
                w->count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Enter a word to search for:\n");
    char search_word[WORD_LEN];
    fgets(search_word, sizeof(search_word), stdin);
    search_word[strcspn(search_word, "\n")] = '\0';

    Word* result = bsearch(search_word, words, MAX_WORDS, sizeof(Word), compare_ignore_case);
    if (result == NULL) {
        printf("Word not found.\n");
    } else {
        printf("'%s' appears %d times.\n", result->word, result->count);
    }

    return 0;
}