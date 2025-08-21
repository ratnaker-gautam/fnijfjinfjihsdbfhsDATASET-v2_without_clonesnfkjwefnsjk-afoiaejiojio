//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100
#define MAX_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE* file, WordCount* word_counts, int num_words) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            int found = 0;
            for (int k = 0; k < num_words; k++) {
                if (strcmp(word, word_counts[k].word) == 0) {
                    word_counts[k].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (i < num_words - 1) {
                    strcpy(word_counts[i].word, word);
                    word_counts[i].count = 1;
                    i++;
                } else {
                    printf("Error: Maximum number of words reached.\n");
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_counts(WordCount* word_counts, int num_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Error: No input file specified.\n");
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    read_file(file, word_counts, num_words);
    fclose(file);
    print_word_counts(word_counts, num_words);
    return 0;
}