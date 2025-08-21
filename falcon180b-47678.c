//Falcon-180B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_text(char* text, WordCount* word_counts) {
    char* word = strtok(text, ",.?!:;\"'");
    while (word!= NULL) {
        word[strcspn(word, "0123456789")] = '\0';
        if (strlen(word) > 0) {
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                if (word_counts[0].word[0] == '\0') {
                    strncpy(word_counts[0].word, word, MAX_WORD_LENGTH - 1);
                } else {
                    printf("Too many unique words (max %d)\n", MAX_WORDS);
                    exit(1);
                }
            }
        }
        word = strtok(NULL, ",.?!:;\"'");
    }
}

void print_word_counts(WordCount* word_counts) {
    printf("Word counts:\n");
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char text[1000000];
    fread(text, 1, sizeof(text), file);
    fclose(file);

    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    process_text(text, word_counts);

    print_word_counts(word_counts);

    return 0;
}