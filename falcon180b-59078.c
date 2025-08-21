//Falcon-180B DATASET v1.0 Category: Text processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    int c;
    int i = 0;
    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            text[i++] = tolower(c);
        }
    }
    text[i] = '\0';
}

void process_text(char *text, WordCount *word_counts, int num_words) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL && num_words > 0) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                return;
            }
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    char text[MAX_WORD_LENGTH * 100];
    read_file(file, text);
    fclose(file);
    int num_words = 0;
    WordCount word_counts[MAX_WORDS];
    process_text(text, word_counts, num_words);
    print_word_counts(word_counts, num_words);
    return 0;
}