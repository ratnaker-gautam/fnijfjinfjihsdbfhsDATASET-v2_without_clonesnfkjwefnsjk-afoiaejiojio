//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *)a;
    struct word_count *word_b = (struct word_count *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    struct word_count word_list[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while (fgets(line, 1024, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);

            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            struct word_count *found_word = bsearch(word, word_list, word_count, sizeof(struct word_count), compare_words);

            if (found_word == NULL) {
                if (word_count >= MAX_WORDS) {
                    printf("Error: Maximum number of unique words exceeded.\n");
                    fclose(file);
                    return 1;
                }

                strcpy(found_word->word, word);
                found_word->count = 1;
                word_count++;
            } else {
                found_word->count++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total words: %d\n", word_count);

    qsort(word_list, word_count, sizeof(struct word_count), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }

    return 0;
}