//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word *word1 = a;
    const struct word *word2 = b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[1000];
    char *word_array[MAX_WORDS];
    int word_count = 0;
    int i;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);
        for (i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], 1);
                word[1] = '\0';
                if (word_count < MAX_WORDS) {
                    word_array[word_count++] = strdup(word);
                }
            }
        }
    }

    qsort(word_array, word_count, sizeof(char*), compare_words);

    printf("Words sorted by frequency:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_array[i], word_count - i);
    }

    fclose(file);

    return 0;
}