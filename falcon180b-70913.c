//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(const char* filename, WordCount* word_counts, int num_words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i = 0;
            while (isalnum(word[i]) && i < MAX_WORD_LENGTH - 1) {
                word_counts[num_words].word[i] = tolower(word[i]);
                i++;
            }
            word_counts[num_words].word[i] = '\0';
            word_counts[num_words].count++;
            num_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void print_word_counts(WordCount* word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    const char* filename = "input.txt";
    WordCount word_counts[100];
    int num_words = 0;

    read_file(filename, word_counts, num_words);
    print_word_counts(word_counts, num_words);

    return 0;
}