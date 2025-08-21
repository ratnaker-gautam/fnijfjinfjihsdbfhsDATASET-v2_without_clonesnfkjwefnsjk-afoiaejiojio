//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        word_counts[i].count = 0;
    }
}

void increment_word_count(WordCount *word_counts, char *word) {
    int word_index = 0;
    while (word_counts[word_index].count > 0 && strcasecmp(word_counts[word_index].word, word)!= 0) {
        word_index++;
    }
    word_counts[word_index].count++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    initialize_word_counts(word_counts, MAX_WORDS);

    char word[MAX_WORD_LENGTH];
    char line[1024];

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH - 1) {
                token[MAX_WORD_LENGTH - 1] = '\0';
            }
            strcpy(word, token);
            if (isalpha(word[0]) || isdigit(word[0])) {
                increment_word_count(word_counts, word);
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(input_file);
    fclose(output_file);

    print_word_counts(word_counts, MAX_WORDS);

    return 0;
}