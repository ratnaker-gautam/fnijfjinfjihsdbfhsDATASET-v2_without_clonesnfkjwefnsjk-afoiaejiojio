//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 2048
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void word_count(FILE* file, WordCount* word_counts, int num_words) {
    char line[MAX_LINE_LENGTH];
    char* word;
    char* delimiters = ",.?!;:'\"-()[]{}<>";
    int i, j;

    for (i = 0; i < num_words; i++) {
        word_counts[i].count = 0;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word = strtok(line, delimiters);
        while (word!= NULL) {
            word[strcspn(word, delimiters)] = '\0';
            for (j = 0; j < num_words; j++) {
                if (strcmp(word, word_counts[j].word) == 0) {
                    word_counts[j].count++;
                    break;
                }
            }
            if (j == num_words) {
                strcpy(word_counts[num_words - 1].word, word);
                num_words++;
                break;
            }
            word = strtok(NULL, delimiters);
        }
    }
}

void print_word_counts(WordCount* word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char* argv[]) {
    FILE* file;
    WordCount word_counts[MAX_NUM_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    word_count(file, word_counts, num_words);

    fclose(file);
    print_word_counts(word_counts, num_words);

    return 0;
}