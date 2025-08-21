//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000

struct word_count {
    char word[256];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *word1 = a;
    const struct word_count *word2 = b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        return 1;
    }

    char line[4096];
    int word_count = 0;
    struct word_count words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > 0 && len < 256 && isalpha(word[0])) {
                int i;
                for (i = 0; i < word_count; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == word_count) {
                    if (word_count >= MAX_WORDS) {
                        fprintf(stderr, "Maximum number of words reached\n");
                        return 1;
                    }
                    strcpy(words[word_count].word, word);
                    words[word_count].count = 1;
                    word_count++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, word_count, sizeof(struct word_count), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}