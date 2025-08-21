//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

struct word_freq {
    char word[MAX_WORD_LENGTH];
    int freq;
};

int compare_word_freq(const void *a, const void *b) {
    struct word_freq *word_a = (struct word_freq *)a;
    struct word_freq *word_b = (struct word_freq *)b;

    return strcmp(word_a->word, word_b->word);
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_WORD_LENGTH + 1];
    int line_num = 0;
    int word_num = 0;
    struct word_freq words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s input_file\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, input_file)!= NULL) {
        line_num++;

        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert all characters to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Count words in line
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            word_num++;

            if (word_num >= MAX_WORDS) {
                printf("Error: maximum number of words (%d) exceeded\n", MAX_WORDS);
                fclose(input_file);
                return 1;
            }

            strncpy(words[word_num].word, token, MAX_WORD_LENGTH);
            words[word_num].word[MAX_WORD_LENGTH - 1] = '\0';
            words[word_num].freq = 1;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(input_file);

    // Sort words by frequency
    qsort(words, word_num, sizeof(struct word_freq), compare_word_freq);

    // Print word frequency
    printf("Line number\tWord\tFrequency\n");
    for (int i = 0; i < word_num; i++) {
        printf("%d\t%s\t%d\n", line_num, words[i].word, words[i].freq);
    }

    return 0;
}