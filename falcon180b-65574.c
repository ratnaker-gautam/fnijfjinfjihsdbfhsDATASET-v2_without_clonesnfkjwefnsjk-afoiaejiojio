//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_input_file(char* filename, WordCount* word_counts) {
    FILE* input_file = fopen(filename, "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", filename);
        exit(1);
    }

    char* line = NULL;
    size_t line_size = 0;
    ssize_t line_length = 0;

    while ((line_length = getline(&line, &line_size, input_file))!= -1) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i = 0;
            while (i < MAX_WORD_LENGTH && tolower(word[i])!= '\0') {
                word_counts[i].word[i] = tolower(word[i]);
                i++;
            }
            word_counts[i].word[i] = '\0';
            word_counts[i].count++;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    WordCount word_counts[MAX_WORDS];

    read_input_file(argv[1], word_counts);
    print_word_counts(word_counts);

    return 0;
}