//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    fseek(file, 0, SEEK_SET);
    fread(text, 1, sizeof(text), file);
}

void process_text(char *text, WordCount words[MAX_WORDS]) {
    char *token;
    int i = 0;

    token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        if (i >= MAX_WORDS) {
            break;
        }
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[MAX_WORDS], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char text[100000];
    WordCount words[MAX_WORDS];

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, text);
    fclose(file);

    process_text(text, words);

    print_word_counts(words, MAX_WORDS);

    return 0;
}