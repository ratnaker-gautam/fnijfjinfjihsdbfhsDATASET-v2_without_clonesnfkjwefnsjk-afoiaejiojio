//Falcon-180B DATASET v1.0 Category: Text processing ; Style: curious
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

void read_file(FILE *file, char *text) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        text[i++] = ch;
    }

    text[i] = '\0';
}

void process_text(char *text, WordCount words[]) {
    char *word;
    char *token;
    int i = 0;

    word = strtok(text, ",.?!;:");

    while (word!= NULL) {
        if (i >= MAX_WORDS) {
            break;
        }

        strcpy(words[i].word, word);
        words[i].count = 1;

        i++;

        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char text[100000];
    WordCount words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(file, text);

    process_text(text, words);

    print_word_counts(words, num_words);

    fclose(file);

    return 0;
}