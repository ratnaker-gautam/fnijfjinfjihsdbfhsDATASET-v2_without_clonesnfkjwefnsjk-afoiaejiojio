//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 1000

struct word_count {
    char *word;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *) a;
    struct word_count *word_b = (struct word_count *) b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *word;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (num_words >= MAX_WORDS) {
                printf("Error: too many unique words.\n");
                exit(1);
            }
            words[num_words].word = strdup(word);
            words[num_words].count = 1;
            num_words++;
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}