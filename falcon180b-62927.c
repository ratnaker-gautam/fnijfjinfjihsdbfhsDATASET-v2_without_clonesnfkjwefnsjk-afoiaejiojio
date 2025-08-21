//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compare_words(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[1024];
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            if (num_words == MAX_WORDS) {
                printf("Error: too many words in file\n");
                fclose(file);
                return 1;
            }

            WordFrequency *current_word = &words[num_words];
            strcpy(current_word->word, word);
            current_word->frequency = 1;

            num_words++;

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    qsort(words, num_words, sizeof(WordFrequency), compare_words);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    fclose(file);
    return 0;
}