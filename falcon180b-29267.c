//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void init_word_counts(WordCount counts[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
    }
}

int is_word(const char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        if (!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    FILE *input_file, *output_file;
    char line[MAX_WORD_LEN];
    WordCount counts[MAX_WORDS];
    init_word_counts(counts);
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }
    while (fgets(line, MAX_WORD_LEN, input_file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (is_word(word)) {
                int i;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(word, counts[i].word) == 0) {
                        counts[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    if (counts[0].count == 0) {
                        strcpy(counts[0].word, word);
                        counts[0].count = 1;
                    } else {
                        printf("Error: too many words in input.\n");
                        return 1;
                    }
                }
            }
            word = strtok(NULL, ",.!?;:");
        }
    }
    fclose(input_file);
    fprintf(output_file, "Alien Language Translation:\n");
    int total_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            total_words += counts[i].count;
            fprintf(output_file, "%s: %d\n", counts[i].word, counts[i].count);
        }
    }
    fprintf(output_file, "Total words: %d\n", total_words);
    fclose(output_file);
    return 0;
}