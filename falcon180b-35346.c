//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    struct word_count *word_table = NULL;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            strcpy(word, token);
            struct word_count *found_word = NULL;
            found_word = bsearch(&word, word_table, word_count, sizeof(struct word_count), compare_words);
            if (found_word == NULL) {
                if (word_count >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    return 1;
                }
                struct word_count *new_word = (struct word_count *)malloc(sizeof(struct word_count));
                strcpy(new_word->word, word);
                new_word->count = 1;
                word_table = (struct word_count *)realloc(word_table, sizeof(struct word_count) * (word_count + 1));
                word_table[word_count] = *new_word;
                word_count++;
            } else {
                found_word->count++;
            }
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    qsort(word_table, word_count, sizeof(struct word_count), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_table[i].word, word_table[i].count);
    }

    free(word_table);
    fclose(file);

    return 0;
}