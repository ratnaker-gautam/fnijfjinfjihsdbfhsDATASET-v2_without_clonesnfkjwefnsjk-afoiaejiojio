//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_text(char* text, WordCount* word_counts, int num_word_counts) {
    char* sentence = strtok(text, ".");
    while (sentence!= NULL) {
        char* word = strtok(sentence, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_word_counts) {
                WordCount new_word_count;
                strcpy(new_word_count.word, word);
                new_word_count.count = 1;
                word_counts[num_word_counts++] = new_word_count;
            }
            word = strtok(NULL, " ");
        }
        sentence = strtok(NULL, ".");
    }
}

void print_word_counts(WordCount* word_counts, int num_word_counts) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* input_file;
    char input_buffer[MAX_SENTENCES];
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_word_counts = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(input_buffer, MAX_SENTENCES, input_file)!= NULL) {
        process_text(input_buffer, word_counts, num_word_counts);
    }

    fclose(input_file);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}